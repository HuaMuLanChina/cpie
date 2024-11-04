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
        template <concepts::PieTensorLike _TensorLike, bool is_Matrix_T>
        class transpose;

        template <concepts::PieTensorLike _TensorLike, bool is_Matrix_T>
        class const_transpose;
    } // namespace views

    template <concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto v_T(const _TensorLike &t);

    template <concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto x_T(const _TensorLike &t);

    template <concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto v_MT(const _TensorLike &t);

    template <concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto x_MT(const _TensorLike &t);

    namespace traits
    {
        using views::const_transpose;
        using views::transpose;
        CPIE_VIEW_TRAITS_DECLARE_KS(
            CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS2(transpose, CPIE_MACRO_TEMPLATE_ARGS1(_TensorLike), CPIE_MACRO_TEMPLATE_ARGS1(is_Matrix_T)),
            CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CONST_CLS2(transpose, CPIE_MACRO_TEMPLATE_ARGS1(_TensorLike), CPIE_MACRO_TEMPLATE_ARGS1(is_Matrix_T)),
            CPIE_MACRO_ARG(CPIE_MACRO_TEMPLATE_ARGS_DEC1(_TensorLike), CPIE_MACRO_TEMPLATE_NONTYPE_ARGS_DEC1(bool, is_Matrix_T)))
    } // namespace traits
}

#endif // CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_TRANSPOSE_HXX