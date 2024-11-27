#ifndef CPIE_MPL_TENSOR_VIEWS_TILE_HXX
#define CPIE_MPL_TENSOR_VIEWS_TILE_HXX

#include "mpl/virtual_primary_template.hpp"
#include "mpl/tensor/TENSOR_DECLARE.HXX"
#include "mpl/OPERATOR_PIPES.HXX"

namespace cpie::mpl
{
    namespace views
    {
        template <typename T, typename Reps>
        class tile_view;

        template <typename T, typename Reps>
        class const_tile_view;

    } // namespace views

    template <typename Reps, typename T>
    _NODISCARD constexpr auto v_tile(T &&v);

    template <size_t... R, typename T>
    _NODISCARD constexpr auto v_tile(T &&v);

    template <typename Reps, typename T>
    _NODISCARD constexpr auto x_tile(T &&v);

    template <size_t... R, typename T>
    _NODISCARD constexpr auto x_tile(T &&v);

    namespace traits
    {
        using views::const_tile_view;
        using views::tile_view;

        CPIE_VIEW_TRAITS_DECLARE_K_T2(tile_view, T, Reps)

    } // namespace traits

    namespace operators::pipes
    {
        namespace details
        {
            template <typename Reps>
            struct dummy_v_tileT;

            template <size_t... R>
            struct dummy_v_tileO1T;
        }

        template <typename Reps>
        [[nodiscard]] constexpr auto v_tile();

        template <size_t... R>
        [[nodiscard]] constexpr auto v_tile();

        template <typename Reps, typename T>
        [[nodiscard]] constexpr auto operator|(T &&, details::dummy_v_tileT<Reps> dummy);

        template <size_t... R, typename T>
        [[nodiscard]] constexpr auto operator|(T &&, details::dummy_v_tileO1T<R...> dummy);

        namespace details
        {
            template <typename Reps>
            struct dummy_x_tileT;
            template <size_t... R>
            struct dummy_x_tileO1T;
        }

        template <typename Reps>
        [[nodiscard]] constexpr auto x_tile();

        template <size_t... R>
        [[nodiscard]] constexpr auto x_tile();

        template <typename Reps, typename T>
        [[nodiscard]] constexpr auto operator|(T &&, details::dummy_x_tileT<Reps> dummy);

        template <size_t... R, typename T>
        [[nodiscard]] constexpr auto operator|(T &&, details::dummy_x_tileO1T<R...> dummy);
        // CPIE_MPL_PIPES_DEC_XV_O1_WITH_TARGS(tile,
        //                                     CPIE_MACRO_ARG(typename Reps), CPIE_MACRO_ARG(Reps),
        //                                     CPIE_MACRO_ARG(size_t... R), CPIE_MACRO_ARG(R...))
    }
}

#endif