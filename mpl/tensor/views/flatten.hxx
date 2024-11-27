#ifndef CPIE_MPL_TENSOR_VIEWS_FLATTEN_HXX
#define CPIE_MPL_TENSOR_VIEWS_FLATTEN_HXX

#include "mpl/core/shape.hpp"
#include "mpl/core/slice.hpp"
#include "mpl/virtual_primary_template.hpp"
#include "mpl/tensor/TENSOR_DECLARE.HXX"
#include "mpl/OPERATOR_PIPES.HXX"

namespace cpie::mpl
{
    namespace views
    {
        /*!
        \brief flatten
        \details flatten have same linear address with source tensor like data T
        \ingroup tensor
        \tparam T source tensor like data to view
        */
        template <concepts::PieTensorLike T>
        class flatten_view;

        /*!
        \brief const_flatten only for read
        \details flatten have same linear address with source tensor like data T
        \ingroup tensor
        \tparam T source tensor like data to view
        */
        template <concepts::PieTensorLike T>
        class const_flatten_view;

    } // namespace views

    template <typename T>
    _NODISCARD constexpr auto v_flatten(T &&v);

    template <typename T>
    _NODISCARD constexpr auto x_flatten(T &&v);

    namespace traits
    {
        using views::const_flatten_view;
        using views::flatten_view;

        CPIE_VIEW_TRAITS_DECLARE_K_T1(flatten_view, T)

    } // namespace traits

    namespace operators::pipes
    {
        CPIE_MPL_PIPES_DEC_XV(flatten)
    } // namespace operators::pipes

}

#endif // CPIE_MPL_TENSOR_VIEWS_FLATTEN_HXX