#ifndef CPIE_MPL_ALGORITHM_ACCUMULATE_HPP
#define CPIE_MPL_ALGORITHM_ACCUMULATE_HPP

#include "mpl/mpl_common_defines.hpp"
#include "mpl/virtual_primary_template.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace alg
        {
            template <template <typename> class BinaryPred, typename T>
            inline constexpr auto accumulate(const T &v, coords_type_t<T> zero = 0);

            template <template <typename> class BinaryPred, size_t axis, typename T, typename I>
            inline constexpr auto accumulate(const T &v, const I &zero);
        }
    }
}

#include "accumulate.inl"
#endif