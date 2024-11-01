#ifndef CPIE_MPL_OPERATION_LINALG_ORDER_HXX
#define CPIE_MPL_OPERATION_LINALG_ORDER_HXX

#include "mpl/common_defines.hpp"
#include <type_traits>

namespace cpie::mpl::math::linalg
{
    /*
    \brief +infinite
    */
    struct INF;
    
    /*
    \brief -infinite
    */
    struct inf;

    struct fro;

    template <int _Ord>
    using ord = std::integral_constant<int, _Ord>;
}

#endif // CPIE_MPL_OPERATION_LINALG_ORDER_HXX