#ifndef CPIE_MPL_UTLS_FOR_SHAPE_I_HXX
#define CPIE_MPL_UTLS_FOR_SHAPE_I_HXX

#include "mpl/core/shape.hpp"
#include "mpl/compute_order.hxx"

namespace cpie
{
    namespace mpl
    {
        namespace utls
        {
            template <concepts::PieShape S, compute_order order = compute_order::inc, typename F>
            constexpr inline void for_shape_i(F f);

            template <concepts::PieShape S, concepts::PieSelect<S> From, concepts::PieSelect<S> To, compute_order order = compute_order::inc, typename F>
            constexpr inline void for_shape_i(F f);
        } // namespace utls
    } // namespace mpl
} // namespace cpie

#endif // CPIE_MPL_UTLS_FOR_SHAPE_I_HXX