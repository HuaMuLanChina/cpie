#ifndef CPIE_MPL_UTLS_FOR_SHAPE_I_HPP
#define CPIE_MPL_UTLS_FOR_SHAPE_I_HPP

#include "mpl/shape.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace utls
        {
            template <concepts::PieShape S, typename F>
            constexpr inline void for_shape_i(F f);
        } // namespace utls
    } // namespace mpl
} // namespace cpie

#include "for_shape_i.inl"

#endif