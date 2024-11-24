#ifndef CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_UNARY_HXX
#define CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_UNARY_HXX

#include "mpl/virtual_primary_template.hpp"
#include "mpl/tensor/TENSOR_DECLARE.HXX"
#include "mpl/OPERATOR_PIPES.HXX"

namespace cpie::mpl
{
    namespace views
    {
        template <concepts::PieTensorLike _TensorLike, typename _UnaryOp>
        class unary;

    } // namespace views

    template <concepts::PieTensorLike _TensorLike, typename _UnaryOp>
    _NODISCARD constexpr auto x_unary(const _TensorLike &t, _UnaryOp unaryF);

    template <template <typename> class _TUnaryOp, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto x_unary(const _TensorLike &t);

    namespace traits
    {
        using views::unary;
        CPIE_EXP_TRAITS_DECLARE_KS_T2(unary, _TensorLike, _UnaryOp)
    } // namespace traits

    namespace pipes
    {
        CPIE_MPL_PIPES_CONST_DEC_WITH_TARGS(x_unary, CPIE_MACRO_ARG(template <typename> class _TUnaryOp), CPIE_MACRO_ARG(_TUnaryOp))
    } // namespace pipes

} // namespace cpie::mpl

#endif // CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_UNARY_HXX