#ifndef PIE_GEOMETRY_MPL_MATH_TENSOR_ELEMENT_WISE_HPP
#define PIE_GEOMETRY_MPL_MATH_TENSOR_ELEMENT_WISE_HPP

#include <type_traits>
#include "mpl/virtual_primary_template.hpp"
#include "mpl/shape.hpp"
#include "functional_op.hpp"

namespace cpie
{
    namespace mpl
    {
        /*爱因斯坦求积参考下*/
        namespace math
        {
            namespace details
            {
                template <std::size_t _i>
                struct _element_wise_loopT
                {
                    template <typename _Op, typename T0, typename T1>
                    inline static constexpr void apply(T0 &p, const T1 &v)
                    {
                        set<_i>(p, _Op{}(get<_i>(p), get<_i>(v)));
                        // std::cout << _i << std::endl;
                        _element_wise_loopT<_i-1>::apply<_Op>(p,v);
                    }

                    template <typename _Op, typename T0>
                    inline static constexpr void apply(T0 &p)
                    {
                        set<_i>(p, _Op{}(get<_i>(p)));
                        // std::cout << _i << std::endl;
                        _element_wise_loopT<_i-1>::apply<_Op>(p);
                    }
                };

                template <>
                struct _element_wise_loopT<0>
                {
                    template <typename _Op, typename T0, typename T1>
                    inline static constexpr void apply(T0 &p, const T1 &v)
                    {
                        set<0>(p, _Op{}(get<0>(p), get<0>(v)));
                    }

                    template <typename _Op, typename T0>
                    inline static constexpr void apply(T0 &p)
                    {
                        set<0>(p, _Op{}(get<0>(p)));
                    }
                };
                
            } // namespace details
            
            template <template <typename> class BinaryPred, typename T0, typename T1>
                requires (shape_idx::shape_equivalent_v<typename dimension<T0>::type, typename dimension<T1>::type> 
                //   dimension<T1>::type shape<1> use brodcasting when dimension<T0>::type not shape<1>
                // || shape_idx::is_shape_1_v<typename dimension<T1>::type> 
                || std::is_arithmetic_v<T1>)
            inline constexpr void inplace_element_wise_op(T0 &p, const T1 &v)
            {
                //现在访问内部元素用的是shape展开flatten之后的线性索引，索引没有轴数必须和tensor的shape的axis相等的约束所以现在可以这样实现
                using d0 = shape_idx::decay_t<typename dimension<T0>::type>;
                using d1 = shape_idx::decay_t<typename dimension<T1>::type>;
                using compute_type = std::common_type_t<coords_type_t<T0>, coords_type_t<T1>>;
                using pred = BinaryPred<compute_type>;
                details::_element_wise_loopT<shape_idx::prod_v<d0>-1>::apply<pred>(p,v);
            }

            template <template <typename> class UnaryPred, typename T0>
            inline constexpr void inplace_element_wise_op(T0 &p)
            {
                using d0 = dimension<T0>::type;
                using compute_type = coords_type_t<T0>;
                using pred = UnaryPred<compute_type>;
                details::_element_wise_loopT<shape_idx::prod_v<d0>-1>::apply<pred>(p);
            }
        } // namespace math
    } /*end mpl*/
} /*end cpie*/
#endif