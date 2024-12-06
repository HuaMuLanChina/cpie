#ifndef CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_TRANSPOSE_HXX
#define CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_TRANSPOSE_HXX

#include "mpl/core/shape.hpp"
#include "mpl/core/slice.hpp"
#include "mpl/virtual_primary_template.hpp"
#include "mpl/tensor/TENSOR_DECLARE.HXX"
#include "mpl/OPERATOR_PIPES.HXX"

namespace cpie
{
    namespace views
    {
        template <concepts::PieTensorLike T, typename _From, typename _To>
        class transpose;

        template <concepts::PieTensorLike T, typename _From, typename _To>
        class const_transpose;
    } // namespace views

    //------------------------------transpose------------------------------
    template <typename T>
    _NODISCARD constexpr auto v_T(T &&t);

    template <typename T>
    _NODISCARD constexpr auto x_T(T &&t);

    template <typename T>
    _NODISCARD constexpr auto v_MT(T &&t);

    template <typename T>
    _NODISCARD constexpr auto x_MT(T &&t);

    //------------------------------moveaxis------------------------------
    template <concepts::PieAxisSelect _From, concepts::PieAxisSelect _To, typename T>
    _NODISCARD constexpr auto v_moveaxis(T &&v);

    template <concepts::PieAxisAselect _From, concepts::PieAxisAselect _To, typename T>
    _NODISCARD constexpr auto v_Moveaxis(T &&v);

    template <concepts::PieAxisSelect _From, concepts::PieAxisSelect _To, typename T>
    _NODISCARD constexpr auto x_moveaxis(T &&v);

    template <concepts::PieAxisAselect _From, concepts::PieAxisAselect _To, typename T>
    _NODISCARD constexpr auto x_Moveaxis(T &&v);

    //------------------------------swap_axis------------------------------

    template <t_normalized_axis A0, t_normalized_axis A1, typename T>
    _NODISCARD constexpr auto v_swapaxes(T &&v);

    template <t_axis A0, t_axis A1, typename T>
    _NODISCARD constexpr auto v_Swapaxes(T &&v);

    template <t_normalized_axis A0, t_normalized_axis A1, typename T>
    _NODISCARD constexpr auto x_swapaxes(T &&v);

    template <t_axis A0, t_axis A1, typename T>
    _NODISCARD constexpr auto x_Swapaxes(T &&v);

    namespace traits
    {
        using views::const_transpose;
        using views::transpose;

        CPIE_VIEW_TRAITS_DECLARE_KS_T3(transpose, T, _From, _To)
    } // namespace traits

    namespace operators::pipes
    {
        CPIE_MPL_PIPES_DEC_XV(T)

        CPIE_MPL_PIPES_DEC_XV(MT)

        CPIE_MPL_PIPES_DEC_XV_WITH_TARGS(moveaxis,
                                         CPIE_MACRO_ARG(concepts::PieAxisSelect _From, concepts::PieAxisSelect _To),
                                         CPIE_MACRO_ARG(_From, _To))

        CPIE_MPL_PIPES_DEC_XV_WITH_TARGS(Moveaxis,
                                         CPIE_MACRO_ARG(concepts::PieAxisAselect _From, concepts::PieAxisAselect _To),
                                         CPIE_MACRO_ARG(_From, _To))

        CPIE_MPL_PIPES_DEC_XV_WITH_TARGS(swapaxes,
                                         CPIE_MACRO_ARG(t_normalized_axis A0, t_normalized_axis A1),
                                         CPIE_MACRO_ARG(A0, A1))

        CPIE_MPL_PIPES_DEC_XV_WITH_TARGS(Swapaxes,
                                         CPIE_MACRO_ARG(t_axis A0, t_axis A1),
                                         CPIE_MACRO_ARG(A0, A1))

    } // namespace operators::pipes

}

#endif // CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_TRANSPOSE_HXX