#ifndef CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_BINARY_HXX
#define CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_BINARY_HXX

#include "mpl/virtual_primary_template.hpp"

#define TRAITS_DECLARE(X)                                                       \
    template <typename _TensorLike0, typename _TensorLike1, typename _BinaryOp> \
    struct X<binary<_TensorLike0, _TensorLike1, _BinaryOp>>;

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

        TRAITS_DECLARE(is_const)
        TRAITS_DECLARE(is_contiguous)
        TRAITS_DECLARE(is_view)
        TRAITS_DECLARE(dimension)
        TRAITS_DECLARE(value_type)
        TRAITS_DECLARE(type_name)
        TRAITS_DECLARE(repr)

        template <typename _TensorLike0, typename _TensorLike1, typename _BinaryOp, t_dimension... K>
        struct access<binary<_TensorLike0, _TensorLike1, _BinaryOp>, K...>;
    } // namespace traits

} // namespace cpie::mpl

#undef TRAITS_DECLARE

#endif // CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_BINARY_HXX