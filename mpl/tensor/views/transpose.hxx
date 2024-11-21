#ifndef CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_TRANSPOSE_HXX
#define CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_TRANSPOSE_HXX

#include "mpl/core/shape.hpp"
#include "mpl/core/slice.hpp"
#include "mpl/virtual_primary_template.hpp"
#include "mpl/tensor/TENSOR_DECLARE.HXX"

namespace cpie::mpl
{
    namespace views
    {
        template <concepts::PieTensorLike _TensorLike, typename _From, typename _To>
        class transpose;

        template <concepts::PieTensorLike _TensorLike, typename _From, typename _To>
        class const_transpose;
    } // namespace views

    //------------------------------transpose------------------------------
    template <concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto v_T(const _TensorLike &t);

    template <concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto x_T(const _TensorLike &t);

    template <concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto v_MT(const _TensorLike &t);

    template <concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto x_MT(const _TensorLike &t);

    //------------------------------moveaxis------------------------------
    template <concepts::PieAxisSelect _From, concepts::PieAxisSelect _To, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto v_moveaxis(const _TensorLike &v);

    template <concepts::PieAxisAselect _From, concepts::PieAxisAselect _To, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto v_moveaxis(const _TensorLike &v);

    template <concepts::PieAxisSelect _From, concepts::PieAxisSelect _To, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto x_moveaxis(const _TensorLike &v);

    template <concepts::PieAxisAselect _From, concepts::PieAxisAselect _To, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto x_moveaxis(const _TensorLike &v);

    //------------------------------swap_axis------------------------------

    template <t_normalized_axis A0, t_normalized_axis A1, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto v_swap_axis(const _TensorLike &v);

    template <t_normalized_axis A0, t_normalized_axis A1, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto x_swap_axis(const _TensorLike &v);

    namespace traits
    {
        using views::const_transpose;
        using views::transpose;

        CPIE_VIEW_TRAITS_DECLARE_KS_T3(transpose, _TensorLike, _From, _To)
    } // namespace traits
}

#endif // CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_TRANSPOSE_HXX