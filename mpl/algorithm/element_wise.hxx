#ifndef CPIE_MPL_ALGORITHM_ELEMENT_WISE_HXX
#define CPIE_MPL_ALGORITHM_ELEMENT_WISE_HXX

#include "mpl/virtual_primary_template.hpp"

namespace cpie
{
    namespace mpl
    {
        /*爱因斯坦求积参考下*/
        namespace alg
        {
            template <template <typename> class BinaryOp, typename T0, typename T1>
                requires(shape_idx::shape_equivalent_v<typename dimension<T0>::type, typename dimension<T1>::type>)
            inline constexpr void inplace_element_wise_op(T0 &p, const T1 &v);

            //TODO: need no template template implimentation
            template <typename T0, typename T1, typename BinaryOp>
                requires(shape_idx::shape_equivalent_v<typename dimension<T0>::type, typename dimension<T1>::type>)
            inline constexpr void inplace_element_wise_op(T0 &p, const T1 &v, BinaryOp op);

            template <template <typename> class UnaryOp, typename T0>
            inline constexpr void inplace_element_wise_op(T0 &p);

            template <template <typename> class BinaryOp, typename T0, typename T1, typename Tmask>
                requires(shape_idx::shape_equivalent_v<typename dimension<T0>::type, typename dimension<T1>::type> &&
                         shape_idx::is_shape_broadcasting_v<dimension_t<T0>, dimension_t<Tmask>>)
            inline constexpr void inplace_element_wise_mop(T0 &p, const T1 &v, const Tmask &mask);

            template <template <typename> class UnaryOp, typename T0, typename Tmask>
                requires(shape_idx::is_shape_broadcasting_v<dimension_t<T0>, dimension_t<Tmask>>)
            inline constexpr void inplace_element_wise_mop(T0 &p, const Tmask &mask);
        } // namespace math
    } /*end mpl*/
} /*end cpie*/

#endif