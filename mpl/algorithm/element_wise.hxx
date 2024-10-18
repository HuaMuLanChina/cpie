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
            //TODO: remove std::is_arithmetic_v<T1> T1 scalar only use broadcasting
            template <template <typename> class BinaryOp, typename T0, typename T1>
                requires(shape_idx::shape_equivalent_v<typename dimension<T0>::type, typename dimension<T1>::type> || std::is_arithmetic_v<T1>)
            inline constexpr void inplace_element_wise_op(T0 &p, const T1 &v);

            template <template <typename> class UnaryOp, typename T0>
            inline constexpr void inplace_element_wise_op(T0 &p);

            template <template <typename> class BinaryOp, typename T0, typename T1, typename Tmask>
                requires((shape_idx::shape_equivalent_v<typename dimension<T0>::type, typename dimension<T1>::type> || std::is_arithmetic_v<T1>) &&
                         shape_idx::is_shape_broadcasting_v<dimension_t<T0>, dimension_t<Tmask>>)
            inline constexpr void inplace_element_wise_mop(T0 &p, const T1 &v, const Tmask &mask);

            template <template <typename> class UnaryOp, typename T0, typename Tmask>
                requires(shape_idx::is_shape_broadcasting_v<dimension_t<T0>, dimension_t<Tmask>>)
            inline constexpr void inplace_element_wise_mop(T0 &p, const Tmask &mask);
        } // namespace math
    } /*end mpl*/
} /*end cpie*/

#endif