#ifndef CPIE_MPL_TENSOR_VIEWS_FLIP_HXX
#define CPIE_MPL_TENSOR_VIEWS_FLIP_HXX

#include "mpl/shape.hpp"
#include "mpl/slice.hpp"
#include "mpl/virtual_primary_template.hpp"
#include "mpl/tensor/TENSOR_DECLARE.HXX"

namespace cpie::mpl
{
    namespace views
    {
        /*!
        \brief flip
        \details flip select axis
        \ingroup tensor
        \tparam T source tensor like data to view
        */
        template <typename T, typename AxisSelect>
        class flip_view;

        /*!
        \brief const_flip only for read
        \details flip select axis
        \ingroup tensor
        \tparam T source tensor like data to view
        */
        template <typename T, typename AxisSelect>
        class const_flip_view;

    } // namespace views

    template <concepts::PieAxisSelect AxisSelect, concepts::PieTensorLike T>
    _NODISCARD constexpr auto v_flip(T &v);

    template <concepts::PieAxisAselect AxisSelect, concepts::PieTensorLike T>
    _NODISCARD constexpr auto v_Flip(T &v);

    template <t_normalized_axis... axis, concepts::PieTensorLike T>
    _NODISCARD constexpr auto v_flip(T &v);

    template <t_axis... axis, concepts::PieTensorLike T>
    _NODISCARD constexpr auto v_Flip(T &v);

    template <concepts::PieAxisSelect AxisSelect, concepts::PieTensorLike T>
    _NODISCARD constexpr auto x_flip(const T &v);

    template <concepts::PieAxisAselect AxisSelect, concepts::PieTensorLike T>
    _NODISCARD constexpr auto x_Flip(const T &v);

    template <t_normalized_axis... axis, concepts::PieTensorLike T>
    _NODISCARD constexpr auto x_flip(const T &v);

    template <t_axis... axis, concepts::PieTensorLike T>
    _NODISCARD constexpr auto x_Flip(const T &v);

    namespace traits
    {
        using views::const_flip_view;
        using views::flip_view;

        CPIE_VIEW_TRAITS_DECLARE_K_T2(flip_view, T, AxisSelect)

    } // namespace traits
}

#endif