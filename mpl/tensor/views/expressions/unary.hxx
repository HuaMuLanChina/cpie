#ifndef CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_UNARY_HXX
#define CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_UNARY_HXX

#include "mpl/virtual_primary_template.hxx"
#include "mpl/tensor/TENSOR_DECLARE.HXX"
#include "mpl/OPERATOR_PIPES.HXX"

namespace cpie
{
    namespace views
    {
        template <concepts::PieTensorLike T, typename _UnaryOp>
        class unary;

    } // namespace views

    template <typename T, typename _UnaryOp>
    _NODISCARD constexpr auto x_unary(T &&t, _UnaryOp unaryF);

    template <template <typename> class _TUnaryOp, typename T>
    _NODISCARD constexpr auto x_unary(T &&t);

    namespace traits
    {
        using views::unary;
        CPIE_EXP_TRAITS_DECLARE_KS_T2(unary, T, _UnaryOp)
    } // namespace traits

    namespace operators::pipes
    {
        CPIE_MPL_PIPES_DEC_FN(x_unary,CPIE_MACRO_ARG(typename _UnaryOp),_UnaryOp)
        CPIE_MPL_PIPES_DEC_WITH_TARGS(x_unary, CPIE_MACRO_ARG(template <typename> class _TUnaryOp), CPIE_MACRO_ARG(_TUnaryOp))
    } // namespace operators::pipes

} // namespace cpie

#endif // CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_UNARY_HXX