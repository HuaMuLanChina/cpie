#ifndef CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_BINARY_HXX
#define CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_BINARY_HXX

#include "mpl/virtual_primary_template.hpp"
#include "mpl/tensor/TENSOR_DECLARE.HXX"
#include "mpl/core/shape.hpp"

namespace cpie::mpl
{
    namespace views
    {
        template <concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1, typename _BinaryOp>
            requires(shape_idx::is_shape_broadcasting_v<dimension_t<_TensorLike0>, dimension_t<_TensorLike1>>)
        class binary;

    } // namespace views

    template <concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1, typename _BinaryOp>
    _NODISCARD constexpr auto x_binary(const _TensorLike0 &t0, const _TensorLike1 &t1, _BinaryOp binaryF);

    template <template <typename> class _TBinaryOp, concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1>
    _NODISCARD constexpr auto x_binary(const _TensorLike0 &t0, const _TensorLike1 &t1);

    namespace traits
    {
        using views::binary;
        CPIE_EXP_TRAITS_DECLARE_KS_T3(binary, _TensorLike0, _TensorLike1, _BinaryOp)
    } // namespace traits

    namespace operators::pipes
    {
        namespace details
        {
            template <template <typename> class _TBinaryOp, concepts::PieTensorLike _TensorLike1>
            struct dummpy_x_binaryT;

            template <typename _BinaryOp, concepts::PieTensorLike _TensorLike1>
            struct dummpy_x_binaryFT;
        } // namespace details

        template <template <typename> class _TBinaryOp, concepts::PieTensorLike _TensorLike1>
        _NODISCARD constexpr auto x_binary(const _TensorLike1 &);

        template <template <typename> class _TBinaryOp, concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1>
        _NODISCARD constexpr auto operator|(const _TensorLike0 &, details::dummpy_x_binaryT<_TBinaryOp, _TensorLike1> dummy);

        template <template <typename> class _TBinaryOp, concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1>
        constexpr auto operator|(_TensorLike0 &&, details::dummpy_x_binaryT<_TBinaryOp, _TensorLike1> dummy) = delete;

        template <typename _BinaryOp, concepts::PieTensorLike _TensorLike1>
        _NODISCARD constexpr auto x_binary(const _TensorLike1 &, _BinaryOp bop);

        template <typename _BinaryOp, concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1>
        _NODISCARD constexpr auto operator|(const _TensorLike0 &, details::dummpy_x_binaryFT<_BinaryOp, _TensorLike1> dummy);

        template <typename _BinaryOp, concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1>
        constexpr auto operator|(_TensorLike0 &&, details::dummpy_x_binaryFT<_BinaryOp, _TensorLike1> dummy) = delete;

    } // namespace operators::pipes

} // namespace cpie::mpl

#endif // CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_BINARY_HXX