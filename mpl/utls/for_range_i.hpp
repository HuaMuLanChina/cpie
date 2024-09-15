#ifndef CPIE_MPL_UTLS_FOR_RANGE_I_HPP
#define CPIE_MPL_UTLS_FOR_RANGE_I_HPP

#include <cstddef> //size_t

namespace cpie
{
    namespace mpl
    {
        namespace utls
        {
            template <size_t I, typename F>
            constexpr void for_range_i(F f);

            template <size_t S,size_t E, typename F>
            constexpr void for_range_i(F f);
        } // namespace utls
    } // namespace mpl
} // namespace cpie

#include "for_range_i.inl"

#endif