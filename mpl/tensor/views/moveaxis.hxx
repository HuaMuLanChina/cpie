#ifndef CPIE_MPL_TENSOR_VIEWS_MOVEAXIS_HXX
#define CPIE_MPL_TENSOR_VIEWS_MOVEAXIS_HXX

#include "mpl/shape.hpp"
#include "mpl/virtual_primary_template.hpp"
#include "mpl/tensor/TENSOR_DECLARE.HXX"

namespace cpie::mpl
{
    namespace views
    {
        template <concepts::PieTensorLike _TensorLike, typename _From, typename _To>
        class moveaxis;

        template <concepts::PieTensorLike _TensorLike, typename _From, typename _To>
        class const_moveaxis;
    } // namespace views

    template <concepts::PieAxisSelect _From, concepts::PieAxisSelect _To, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto v_moveaxis(const _TensorLike &v);

    template <concepts::PieAxisAselect _From, concepts::PieAxisAselect _To, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto v_moveaxis(const _TensorLike &v);

    template <concepts::PieAxisSelect _From, concepts::PieAxisSelect _To, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto x_moveaxis(const _TensorLike &v);

    template <concepts::PieAxisAselect _From, concepts::PieAxisAselect _To, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto x_moveaxis(const _TensorLike &v);

    namespace traits
    {
        using views::const_moveaxis;
        using views::moveaxis;

        CPIE_VIEW_TRAITS_DECLARE_KS_T3(moveaxis, _TensorLike, _From, _To)

    } // namespace traits
}

#endif