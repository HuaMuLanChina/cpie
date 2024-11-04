#ifndef CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_CONSTANTS_HXX
#define CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_CONSTANTS_HXX

#include "mpl/virtual_primary_template.hpp"
#include "mpl/tensor/TENSOR_DECLARE.HXX"

namespace cpie::mpl
{
    namespace views
    {
        template <typename T, T _Value, concepts::PieShape _Tshape>
        class constants;
    } // namespace views

    template <typename T, T _Value, concepts::PieShape _Tshape>
    _NODISCARD constexpr auto x_constants();

    template <typename T, T _Value, t_dimension... Indices>
    _NODISCARD constexpr auto x_constants();

    template <typename T, T _Value, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto x_constants_like(_MAYBE_UNUSED const _TensorLike &);

    namespace traits
    {
        using views::constants;
        CPIE_EXP_TRAITS_DECLARE_KS(
            CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS3(constants, CPIE_MACRO_TEMPLATE_ARGS1(T), CPIE_MACRO_TEMPLATE_ARGS1(_Value), CPIE_MACRO_TEMPLATE_ARGS1(_Tshape)),
            CPIE_MACRO_ARG(CPIE_MACRO_TEMPLATE_ARGS_DEC1(T), CPIE_MACRO_TEMPLATE_NONTYPE_ARGS_DEC1(T, _Value), CPIE_MACRO_TEMPLATE_ARGS_DEC1(_Tshape)))
    } // namespace traits

} // namespace cpie::mpl

#endif