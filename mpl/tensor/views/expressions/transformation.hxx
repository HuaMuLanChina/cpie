#ifndef CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_TRANSFORMATION_HXX
#define CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_TRANSFORMATION_HXX

#include "mpl/shape.hpp"
#include "mpl/slice.hpp"
#include "mpl/virtual_primary_template.hpp"

#define TRAITS_DECLARE(X)             \
    template <typename T, typename F> \
    struct X<transformation<T, F>>;

namespace cpie
{
    namespace mpl
    {
        namespace views
        {
            template <typename T, typename F>
            class transformation;

            struct make_exp_transformation
            {
                template <typename F, typename _TensorLike>
                constexpr static auto make_view(const _TensorLike &t);
            };
        } // namespace views

        template <typename F, typename _TensorLike>
        constexpr auto transform(const _TensorLike &t);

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

            template <typename T, typename F, t_dimension... K>
            struct access<transformation<T, F>, K...>;
        } // namespace traits
    }
}

#undef TRAITS_DECLARE

#endif // CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_TRANSFORMATION_HXX