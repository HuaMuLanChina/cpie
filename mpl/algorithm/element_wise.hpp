#ifndef CPIE_MPL_ALGORITHM_ELEMENT_WISE_HPP
#define CPIE_MPL_ALGORITHM_ELEMENT_WISE_HPP

#include "mpl/virtual_primary_template.hpp"

namespace cpie
{
    namespace mpl
    {
        /*爱因斯坦求积参考下*/
        namespace alg
        {
            template <template <typename> class BinaryPred, typename T0, typename T1>
                requires(shape_idx::shape_equivalent_v<typename dimension<T0>::type, typename dimension<T1>::type>
                         || std::is_arithmetic_v<T1>)
            inline constexpr void inplace_element_wise_op(T0 &p, const T1 &v);

            template <template <typename> class UnaryPred, typename T0>
            inline constexpr void inplace_element_wise_op(T0 &p);
        } // namespace math
    } /*end mpl*/
} /*end cpie*/

#include "element_wise.inl"

#endif