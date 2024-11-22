#ifndef CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_TRANSPOSE_HXX
#define CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_TRANSPOSE_HXX

#include "mpl/core/shape.hpp"
#include "mpl/core/slice.hpp"
#include "mpl/virtual_primary_template.hpp"
#include "mpl/tensor/TENSOR_DECLARE.HXX"
#include "mpl/tensor/views/VIEW_PIPES.HXX"

namespace cpie::mpl
{
    namespace views
    {
        template <concepts::PieTensorLike T, typename _From, typename _To>
        class transpose;

        template <concepts::PieTensorLike T, typename _From, typename _To>
        class const_transpose;
    } // namespace views

    //------------------------------transpose------------------------------
    template <concepts::PieTensorLike T>
    _NODISCARD constexpr auto v_T(T &t);

    template <concepts::PieTensorLike T>
    _NODISCARD constexpr auto x_T(const T &t);

    template <concepts::PieTensorLike T>
    _NODISCARD constexpr auto v_MT(T &t);

    template <concepts::PieTensorLike T>
    _NODISCARD constexpr auto x_MT(const T &t);

    //------------------------------moveaxis------------------------------
    template <concepts::PieAxisSelect _From, concepts::PieAxisSelect _To, concepts::PieTensorLike T>
    _NODISCARD constexpr auto v_moveaxis(T &v);

    template <concepts::PieAxisAselect _From, concepts::PieAxisAselect _To, concepts::PieTensorLike T>
    _NODISCARD constexpr auto v_moveaxis(T &v);

    template <concepts::PieAxisSelect _From, concepts::PieAxisSelect _To, concepts::PieTensorLike T>
    _NODISCARD constexpr auto x_moveaxis(const T &v);

    template <concepts::PieAxisAselect _From, concepts::PieAxisAselect _To, concepts::PieTensorLike T>
    _NODISCARD constexpr auto x_moveaxis(const T &v);

    //------------------------------swap_axis------------------------------

    template <t_normalized_axis A0, t_normalized_axis A1, concepts::PieTensorLike T>
    _NODISCARD constexpr auto v_swap_axis(T &v);

    template <t_normalized_axis A0, t_normalized_axis A1, concepts::PieTensorLike T>
    _NODISCARD constexpr auto x_swap_axis(const T &v);

    namespace traits
    {
        using views::const_transpose;
        using views::transpose;

        CPIE_VIEW_TRAITS_DECLARE_KS_T3(transpose, T, _From, _To)
    } // namespace traits

    namespace pipes
    {
        CPIE_VIEWS_PIPES_DEC_XV(T, concepts::PieTensorLike T)

        CPIE_VIEWS_PIPES_DEC_XV(MT, concepts::PieTensorLike T)

        CPIE_VIEWS_PIPES_DEC_XV_O1(moveaxis,
                                   CPIE_MACRO_ARG(concepts::PieAxisSelect _From, concepts::PieAxisSelect _To, concepts::PieTensorLike T),
                                   CPIE_MACRO_ARG(concepts::PieAxisAselect _From, concepts::PieAxisAselect _To, concepts::PieTensorLike T))

    } // namespace pipes

}

#endif // CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_TRANSPOSE_HXX