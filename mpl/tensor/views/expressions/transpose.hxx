#ifndef CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_TRANSPOSE_HXX
#define CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_TRANSPOSE_HXX

#include "mpl/shape.hpp"
#include "mpl/slice.hpp"
#include "mpl/virtual_primary_template.hpp"

#define TRAITS_DECLARE(X) \
    template <typename _TensorLike> \
    struct X<transpose<_TensorLike>>;

namespace cpie::mpl
{
    namespace views
    {
        template <typename _TensorLike>
        class transpose;
    } // namespace views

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

        template <typename _TensorLike, t_dimension... K>
        struct access<transpose<_TensorLike>, K...>;
    } // namespace traits
}

#undef TRAITS_DECLARE

#endif // CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_TRANSPOSE_HXX