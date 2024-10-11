
#include <type_traits>
#include "mpl/shape.hpp"
#include "mpl/functional.hpp"
#include "mpl/utls/for_range_i.hpp"

namespace cpie
{
    namespace mpl
    {
        /*爱因斯坦求积参考下*/
        namespace alg
        {
            namespace details
            {
                struct element_wise
                {
                    template <typename _Op, typename T0, typename T1, typename Tmask>
                    inline static constexpr void apply(T0 &p, const T1 &v, const Tmask &mask)
                    {
                        utls::for_range_i<shape_idx::prod_v<dimension_t<T0>>>(
                            [&](auto i)
                            {
                                if (get<i>(mask))
                                    set<i>(p, _Op{}(get<i>(p), get<i>(v)));
                            });
                    }

                    template <typename _Op, typename T0, typename Tmask>
                    inline static constexpr void apply(T0 &p, const Tmask &mask)
                    {
                        utls::for_range_i<shape_idx::prod_v<dimension_t<T0>>>(
                            [&](auto i)
                            {
                                if (get<i>(mask))
                                    set<i>(p, _Op{}(get<i>(p)));
                            });
                    }
                };
            } // end details

            template <template <typename> class BinaryOp, typename T0, typename T1>
                requires(shape_idx::shape_equivalent_v<typename dimension<T0>::type, typename dimension<T1>::type> || std::is_arithmetic_v<T1>)
            inline constexpr void inplace_element_wise_op(T0 &p, const T1 &v)
            {
                // 现在访问内部元素用的是shape展开flatten之后的线性索引，索引没有轴数必须和tensor的shape的axis相等的约束所以现在可以这样实现
                using d0 = shape_idx::decay_t<typename dimension<T0>::type>;
                using d1 = shape_idx::decay_t<typename dimension<T1>::type>;
                using compute_type = std::common_type_t<coords_type_t<T0>, coords_type_t<T1>>;
                using op = BinaryOp<compute_type>;
                details::element_wise::apply<op>(p, v, true);
            }

            template <template <typename> class UnaryOp, typename T0>
            inline constexpr void inplace_element_wise_op(T0 &p)
            {
                using d0 = dimension<T0>::type;
                using compute_type = coords_type_t<T0>;
                using op = UnaryOp<compute_type>;
                details::element_wise::apply<op>(p, true);
            }

            template <template <typename> class BinaryOp, typename T0, typename T1, typename Tmask>
                requires(shape_idx::shape_equivalent_v<typename dimension<T0>::type, typename dimension<T1>::type> || std::is_arithmetic_v<T1>)
            inline constexpr void inplace_element_wise_mop(T0 &p, const T1 &v, const Tmask &mask)
            {
                // 现在访问内部元素用的是shape展开flatten之后的线性索引，索引没有轴数必须和tensor的shape的axis相等的约束所以现在可以这样实现
                using d0 = shape_idx::decay_t<typename dimension<T0>::type>;
                using d1 = shape_idx::decay_t<typename dimension<T1>::type>;
                using compute_type = std::common_type_t<coords_type_t<T0>, coords_type_t<T1>>;
                using op = BinaryOp<compute_type>;
                details::element_wise::apply<op>(p, v, mask);
            }

            template <template <typename> class UnaryOp, typename T0, typename Tmask>
            inline constexpr void inplace_element_wise_mop(T0 &p, const Tmask &mask)
            {
                using d0 = dimension<T0>::type;
                using compute_type = coords_type_t<T0>;
                using op = UnaryOp<compute_type>;
                details::element_wise::apply<op>(p, mask);
            }
        } // namespace math
    } /*end mpl*/
} /*end cpie*/