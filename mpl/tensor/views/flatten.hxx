#ifndef CPIE_MPL_TENSOR_VIEWS_FLATTEN_HXX
#define CPIE_MPL_TENSOR_VIEWS_FLATTEN_HXX

#include "mpl/shape.hpp"
#include "mpl/slice.hpp"
#include "mpl/virtual_primary_template.hpp"
#include "mpl/tensor/TENSOR_DECLARE.HXX"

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

        struct make_flatten
        {
            template <typename _TensorLike>
            constexpr static auto make_view(_TensorLike &v);
        };

        struct make_const_flatten
        {
            template <typename _TensorLike>
            constexpr static auto make_view(const _TensorLike &v);
        };
    } // namespace views

    template <concepts::PieTensorLike _TensorLike>
    constexpr auto v_flatten(_TensorLike &v);

    template <concepts::PieTensorLike _TensorLike>
    constexpr auto cv_flatten(const _TensorLike &v);

    namespace traits
    {
        using views::flatten_view;
        using views::const_flatten_view;
        
        CPIE_VIEW_TRAITS_DECLARE_KS_T1(flatten_view, _TensorLike)

    } // namespace traits
}

#endif // CPIE_MPL_TENSOR_VIEWS_FLATTEN_HXX