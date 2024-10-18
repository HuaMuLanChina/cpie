#ifndef CPIE_MPL_TENSOR_VIEWS_CONCATENATE_HXX
#define CPIE_MPL_TENSOR_VIEWS_CONCATENATE_HXX

#include "mpl/virtual_primary_template.hpp"
#include "mpl/tensor/TENSOR_DECLARE.HXX"

namespace cpie::mpl
{
    namespace views
    {
        template <typename _TensorLike0, typename _TensorLike1>
        class concatenate;

        template <typename _TensorLike0, typename _TensorLike1>
        class const_concatenate;

        struct make_concatenate
        {
            template <typename _TensorLike0, typename _TensorLike1>
            constexpr static auto make_view(_TensorLike0 &, _TensorLike1 &);
        };

        struct make_const_concatenate
        {
            template <typename _TensorLike0, typename _TensorLike1>
            constexpr static auto make_view(const _TensorLike0 &, const _TensorLike1 &);
        };
    } // namespace views

    template <typename _TensorLike0, typename _TensorLike1>
        requires(!is_const_v<_TensorLike0> && !is_const_v<_TensorLike1>)
    constexpr auto concat(_TensorLike0 &, _TensorLike1 &);

    template <typename _TensorLike0, typename _TensorLike1>
    constexpr auto cconcat(const _TensorLike0 &, const _TensorLike1 &);

    namespace traits
    {
        using namespace views;

        CPIE_VIEW_TRAITS_DECLARE_KS_T2(concatenate, _TensorLike0, _TensorLike1)

    } // namespace traits
} // namespace cpie::mpl

#endif