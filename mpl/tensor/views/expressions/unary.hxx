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

    namespace operators::pipes
    {
        namespace details
        {
            template <typename _UnaryOp>
            struct dummy_x_unaryFT;
        } // namespace details

        template <typename _UnaryOp>
        _NODISCARD constexpr auto x_unary(_UnaryOp uop);

        template <typename _UnaryOp, concepts::PieTensorLike T>
        _NODISCARD constexpr auto operator|(const T &, details::dummy_x_unaryFT<_UnaryOp> dummy);

        template <typename _UnaryOp, concepts::PieTensorLike T>
        _NODISCARD constexpr auto operator|(T &&, details::dummy_x_unaryFT<_UnaryOp> dummy) = delete;

        CPIE_MPL_PIPES_CONST_DEC_WITH_TARGS(x_unary, CPIE_MACRO_ARG(template <typename> class _TUnaryOp), CPIE_MACRO_ARG(_TUnaryOp))
    } // namespace operators::pipes

} // namespace cpie::mpl

#endif // CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_UNARY_HXX