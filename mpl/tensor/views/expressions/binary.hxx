#ifndef CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_BINARY_HXX
#define CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_BINARY_HXX

#include "mpl/virtual_primary_template.hpp"
#include "mpl/tensor/TENSOR_DECLARE.HXX"
#include "mpl/core/shape.hpp"

namespace cpie::mpl
{
    namespace views
    {
        template <concepts::PieTensorLike T0, concepts::PieTensorLike T1, typename _BinaryOp>
            requires(shape_idx::is_shape_broadcasting_v<dimension_t<T0>, dimension_t<T1>>)
        class binary;

    } // namespace views

    template <typename T0, typename T1, typename _BinaryOp>
    _NODISCARD constexpr auto x_binary(T0 &&t0, T1 &&t1, _BinaryOp binaryF);

    template <template <typename> class _TBinaryOp, typename T0, typename T1>
    _NODISCARD constexpr auto x_binary(T0 &&t0, T1 &&t1);

    namespace traits
    {
        using views::binary;
        CPIE_EXP_TRAITS_DECLARE_KS_T3(binary, T0, T1, _BinaryOp)
    } // namespace traits

    namespace operators::pipes
    {
        namespace details
        {
            template <template <typename> class _TBinaryOp, typename T1>
            struct dummpy_x_binaryT;

            template <typename _BinaryOp, typename T1>
            struct dummpy_x_binaryFT;
        } // namespace details

        template <template <typename> class _TBinaryOp, typename T1>
        _NODISCARD constexpr auto x_binary(T1 &&);

        template <template <typename> class _TBinaryOp, typename T0, typename T1>
        _NODISCARD constexpr auto operator|(T0 &&, details::dummpy_x_binaryT<_TBinaryOp, T1> dummy);

        template <typename _BinaryOp, typename T1>
        _NODISCARD constexpr auto x_binary(T1 &&, _BinaryOp bop);

        template <typename _BinaryOp, typename T0, typename T1>
        _NODISCARD constexpr auto operator|(T0 &&, details::dummpy_x_binaryFT<_BinaryOp, T1> dummy);

    } // namespace operators::pipes

} // namespace cpie::mpl

#endif // CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_BINARY_HXX