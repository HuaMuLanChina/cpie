#ifndef CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_BINARY_HXX
#define CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_BINARY_HXX

#include "mpl/virtual_primary_template.hpp"
#include "mpl/tensor/TENSOR_DECLARE.HXX"

namespace cpie::mpl
{
    namespace views
    {
        template <typename _TensorLike0, typename _TensorLike1, typename _BinaryOp>
        class binary;

        struct make_exp_binary
        {
            template <typename _BinaryOp, typename _TensorLike0, typename _TensorLike1>
            constexpr static auto make_view(const _TensorLike0 &t0, const _TensorLike1 &t1);
        };
    } // namespace views

    template <typename _BinaryOp, typename _TensorLike0, typename _TensorLike1>
    constexpr auto bop(const _TensorLike0 &t0, const _TensorLike1 &t1);

    namespace traits
    {
        using namespace views;
        CPIE_EXP_TRAITS_DECLARE_KS_T3(binary, _TensorLike0, _TensorLike1, _BinaryOp)
    } // namespace traits

} // namespace cpie::mpl

#endif // CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_BINARY_HXX