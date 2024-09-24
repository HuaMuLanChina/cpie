#ifndef CPIE_MPL_UTLS_FOR_BROADCASTING_I
#define CPIE_MPL_UTLS_FOR_BROADCASTING_I

namespace cpie::mpl::utls
{
    template <typename _Tshape0, typename _Tshape1, typename F>
    constexpr void for_broadcasting_i(F f);
}

#include "for_broadcasting_i.inl"

#endif