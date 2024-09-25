#ifndef CPIE_MPL_UTLS_FOR_BROADCASTING_I
#define CPIE_MPL_UTLS_FOR_BROADCASTING_I

#include "mpl/shape.hpp"

namespace cpie::mpl::utls
{
    template <typename _Tshape0, typename _Tshape1, typename F>
        requires(shape_idx::is_shape_broadcasting_v<_Tshape0, _Tshape1>)
    constexpr void for_broadcasting_i(F f);
}

#include "for_broadcasting_i.inl"

#endif