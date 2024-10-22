#ifndef CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_TRANSPOSE_HXX
#define CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_TRANSPOSE_HXX

#include "mpl/shape.hpp"
#include "mpl/slice.hpp"
#include "mpl/virtual_primary_template.hpp"
#include "mpl/tensor/TENSOR_DECLARE.HXX"

namespace cpie::mpl
{
    namespace views
    {
        template <concepts::PieTensorLike _TensorLike>
        class transpose;

        struct make_exp_transpose
        {
            template <typename _TensorLike>
            constexpr static auto make_view(const _TensorLike &t);
        };
    } // namespace views

    template <concepts::PieTensorLike _TensorLike>
    constexpr auto x_T(const _TensorLike &t);

    namespace traits
    {
        using namespace views;

        CPIE_EXP_TRAITS_DECLARE_KS_T1(transpose, _TensorLike)

    } // namespace traits
}

#endif // CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_TRANSPOSE_HXX