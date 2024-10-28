#ifndef CPIE_MPL_MATH_LINALG_ORDER_HXX
#define CPIE_MPL_MATH_LINALG_ORDER_HXX

#include "mpl/mpl_common_defines.hpp"
#include <type_traits>

namespace cpie::mpl::math::linalg
{
    struct INF;
    struct inf;
    template <int _Ord>
    using ord = std::integral_constant<int, _Ord>;

}

#endif // CPIE_MPL_MATH_LINALG_ORDER_HXX