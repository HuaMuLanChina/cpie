#ifndef CPIE_MPL_MATH_LINALG_NORMALIZE_HXX
#define CPIE_MPL_MATH_LINALG_NORMALIZE_HXX

#include "mpl/mpl_common_defines.hpp"

namespace cpie::mpl::math::linalg
{
    template <typename T, typename Ord, t_dimension AXIS = 0>
    inline constexpr auto norm(T &v);

    template <typename T, typename Ord, t_dimension AXIS = 0>
    inline constexpr void normlize(T &v);
} // cpie::mpl::math::linalg

#endif // CPIE_MPL_MATH_LINALG_NORMALIZE_HXX