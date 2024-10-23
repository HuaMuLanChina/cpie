#ifndef CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_UNARY_HXX
#define CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_UNARY_HXX

#include "mpl/virtual_primary_template.hpp"
#include "mpl/tensor/TENSOR_DECLARE.HXX"

namespace cpie::mpl
{
    namespace views
    {
        template <concepts::PieTensorLike _TensorLike, typename _UnaryOp>
        class unary;

        struct make_exp_unary
        {
            template <typename _TensorLike, typename _UnaryOp>
            constexpr static auto make_view(const _TensorLike &t, _UnaryOp unaryF);
        };
    } // namespace views

    template <concepts::PieTensorLike _TensorLike, typename _UnaryOp>
    constexpr auto x_unary(const _TensorLike &t, _UnaryOp unaryF);

    template <template <typename> class _TUnaryOp, concepts::PieTensorLike _TensorLike>
    constexpr auto x_unary(const _TensorLike &t);

    namespace traits
    {
        using views::unary;
        CPIE_EXP_TRAITS_DECLARE_KS_T2(unary, _TensorLike, _UnaryOp)
    } // namespace traits

} // namespace cpie::mpl

#endif // CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_UNARY_HXX