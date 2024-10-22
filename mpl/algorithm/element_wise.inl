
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
                        if constexpr (std::is_same_v<Tmask, bool>)
                        {
                            if (mask)
                                utls::for_range_i<shape_idx::prod_v<dimension_t<T0>>, compute_order::any_order>(
                                    [&](auto i)
                                    {
                                        set<i>(p, _Op{}(get<i>(p), get<i>(v)));
                                    });
                        }
                        else
                        {
                            using shape = dimension_t<T0>;
                            using mask_shape = dimension_t<Tmask>;
                            utls::for_range_i<shape_idx::prod_v<dimension_t<T0>>, compute_order::any_order>(
                                [&](auto i)
                                {
                                    using sel = shape_idx::map_linear_2_select_t<shape, i>;
                                    using msel = shape_idx::broadcasting_correspondence_t<mask_shape, shape, sel>;
                                    if (get<msel>(mask))
                                        set<i>(p, _Op{}(get<i>(p), get<i>(v)));
                                });
                        }
                    }

                    template <typename _Op, typename T0, typename Tmask>
                    inline static constexpr void apply(T0 &p, const Tmask &mask)
                    {
                        if constexpr (std::is_same_v<Tmask, bool>)
                        {
                            if (mask)
                                utls::for_range_i<shape_idx::prod_v<dimension_t<T0>>, compute_order::any_order>(
                                    [&](auto i)
                                    {
                                        set<i>(p, _Op{}(get<i>(p)));
                                    });
                        }
                        else
                        {
                            using shape = dimension_t<T0>;
                            using mask_shape = dimension_t<Tmask>;
                            utls::for_range_i<shape_idx::prod_v<dimension_t<T0>>, compute_order::any_order>(
                                [&](auto i)
                                {
                                    using sel = shape_idx::map_linear_2_select_t<shape, i>;
                                    using msel = shape_idx::broadcasting_correspondence_t<mask_shape, shape, sel>;
                                    if (get<msel>(mask))
                                        set<i>(p, _Op{}(get<i>(p)));
                                });
                        }
                    }
                };
            } // end details

            template <template <typename> class BinaryOp, typename T0, typename T1>
                requires(shape_idx::shape_equivalent_v<typename dimension<T0>::type, typename dimension<T1>::type> || std::is_arithmetic_v<T1>)
            inline constexpr void inplace_element_wise_op(T0 &p, const T1 &v)
            {
                using compute_type = std::common_type_t<value_type_t<T0>, value_type_t<T1>>;
                using op = BinaryOp<compute_type>;
                utls::for_range_ib_inplace<shape_idx::prod_v<dimension_t<T0>>, op>(p, v, true);
            }

            template <template <typename> class UnaryOp, typename T0>
            inline constexpr void inplace_element_wise_op(T0 &p)
            {
                using d0 = dimension<T0>::type;
                using compute_type = value_type_t<T0>;
                using op = UnaryOp<compute_type>;
                // details::element_wise::apply<op>(p, true);
                utls::for_range_iu_inplace<shape_idx::prod_v<dimension_t<T0>>, op>(p, true);
            }

            template <template <typename> class BinaryOp, typename T0, typename T1, typename Tmask>
                requires((shape_idx::shape_equivalent_v<typename dimension<T0>::type, typename dimension<T1>::type> || std::is_arithmetic_v<T1>) &&
                         shape_idx::is_shape_broadcasting_v<dimension_t<T0>, dimension_t<Tmask>>)
            inline constexpr void inplace_element_wise_mop(T0 &p, const T1 &v, const Tmask &mask)
            {
                // 现在访问内部元素用的是shape展开flatten之后的线性索引，索引没有轴数必须和tensor的shape的axis相等的约束所以现在可以这样实现
                using d0 = shape_idx::decay_t<typename dimension<T0>::type>;
                using d1 = shape_idx::decay_t<typename dimension<T1>::type>;
                using compute_type = std::common_type_t<value_type_t<T0>, value_type_t<T1>>;
                using op = BinaryOp<compute_type>;
                utls::for_range_ib_inplace<shape_idx::prod_v<dimension_t<T0>>, op>(p, v, mask);
            }

            template <template <typename> class UnaryOp, typename T0, typename Tmask>
                requires(shape_idx::is_shape_broadcasting_v<dimension_t<T0>, dimension_t<Tmask>>)
            inline constexpr void inplace_element_wise_mop(T0 &p, const Tmask &mask)
            {
                using d0 = dimension<T0>::type;
                using compute_type = value_type_t<T0>;
                using op = UnaryOp<compute_type>;
                details::element_wise::apply<op>(p, mask);
                utls::for_range_iu_inplace<shape_idx::prod_v<dimension_t<T0>>, op>(p, mask);
            }
        } // namespace math
    } /*end mpl*/
} /*end cpie*/