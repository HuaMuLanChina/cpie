#ifndef CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_UNARY_HXX
#define CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_UNARY_HXX

#include "mpl/virtual_primary_template.hpp"

#define TRAITS_DECLARE(X)                              \
    template <typename _TensorLike, typename _UnaryOp> \
    struct X<unary<_TensorLike, _UnaryOp>>;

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

        TRAITS_DECLARE(is_const)
        TRAITS_DECLARE(is_contiguous)
        TRAITS_DECLARE(is_view)
        TRAITS_DECLARE(dimension)
        TRAITS_DECLARE(value_type)
        TRAITS_DECLARE(type_name)
        TRAITS_DECLARE(repr)

        template <typename _TensorLike, typename _UnaryOp, t_dimension... K>
        struct access<unary<_TensorLike, _UnaryOp>, K...>;
    } // namespace traits

} // namespace cpie::mpl

#undef TRAITS_DECLARE

#endif // CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_UNARY_HXX