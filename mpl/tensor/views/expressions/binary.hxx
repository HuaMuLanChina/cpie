#ifndef CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_BINARY_HXX
#define CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_BINARY_HXX

#include "mpl/virtual_primary_template.hpp"
#include "mpl/tensor/TENSOR_DECLARE.HXX"
#include "mpl/shape.hpp"

namespace cpie::mpl
{
    namespace views
    {
        template <concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1, typename _BinaryOp>
            requires(shape_idx::is_shape_broadcasting_v<dimension_t<_TensorLike0>, dimension_t<_TensorLike1>>)
        class binary;

        struct make_exp_binary
        {
            template <typename _TensorLike0, typename _TensorLike1, typename _BinaryOp>
            constexpr static auto make_view(const _TensorLike0 &t0, const _TensorLike1 &t1, _BinaryOp binaryF);
        };
    } // namespace views

    template <concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1, typename _BinaryOp>
    constexpr auto x_binary(const _TensorLike0 &t0, const _TensorLike1 &t1, _BinaryOp binaryF);

    template <template <typename> class _TBinaryOp, concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1>
    constexpr auto x_binary(const _TensorLike0 &t0, const _TensorLike1 &t1);

    namespace traits
    {
        using views::binary;
        CPIE_EXP_TRAITS_DECLARE_KS_T3(binary, _TensorLike0, _TensorLike1, _BinaryOp)
    } // namespace traits

} // namespace cpie::mpl

#endif // CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_BINARY_HXX