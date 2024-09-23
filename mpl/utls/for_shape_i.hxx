#ifndef CPIE_MPL_UTLS_FOR_SHAPE_I_HXX
#define CPIE_MPL_UTLS_FOR_SHAPE_I_HXX

#include "mpl/shape.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace utls
        {
            template <concepts::PieShape S, typename F>
            constexpr inline void for_shape_i(F f);

            template <concepts::PieShape S, concepts::PieSelect<S> From, concepts::PieSelect<S> To, typename F>
            constexpr inline void for_shape_i(F f);
        } // namespace utls
    } // namespace mpl
} // namespace cpie

#endif // CPIE_MPL_UTLS_FOR_SHAPE_I_HXX