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
            inline constexpr void inplace_element_wise_op(T0 &p, const T1 &v);

            template <template <typename> class UnaryPred, typename T0>
            inline constexpr void inplace_element_wise_op(T0 &p);
        } // namespace math
    } /*end mpl*/
} /*end cpie*/

#include "element_wise.inl"

#endif