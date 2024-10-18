#ifndef CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_UNARY_HXX
#define CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_UNARY_HXX

#include "mpl/virtual_primary_template.hpp"
#include "mpl/tensor/TENSOR_DECLARE.HXX"

namespace cpie::mpl
{
    namespace views
    {
        template <typename _TensorLike, typename _UnaryOp>
        class unary;

        struct make_exp_unary
        {
            template <typename _UnaryOp, typename _TensorLike>
            constexpr static auto make_view(const _TensorLike &t);
        };
    } // namespace views

    template <typename _UnaryOp, typename _TensorLike>
    constexpr auto uop(const _TensorLike &t);

    namespace traits
    {
        using namespace views;

        CPIE_EXP_TRAITS_DECLARE_KS_T2(unary, _TensorLike, _UnaryOp)

    } // namespace traits

} // namespace cpie::mpl

#endif // CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_UNARY_HXX