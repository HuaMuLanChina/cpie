#ifndef CPIE_MPL_MATH_LINALG_NORM_HXX
#define CPIE_MPL_MATH_LINALG_NORM_HXX

#include "mpl/common_defines.hpp"

namespace cpie::mpl::math::linalg
{
    template <typename Ord, typename T>
    inline constexpr auto norm(const T &v);

    template <t_axis AXIS, typename Ord, typename T>
    inline constexpr auto norm(const T &v);

    template <t_axis AXIS0, t_axis AXIS1, typename Ord, typename T>
    inline constexpr auto norm(const T &v);
} // cpie::mpl::math::linalg

#endif // CPIE_MPL_MATH_LINALG_NORM_HXX