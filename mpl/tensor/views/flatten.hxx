#ifndef CPIE_MPL_TENSOR_VIEWS_FLATTEN_HXX
#define CPIE_MPL_TENSOR_VIEWS_FLATTEN_HXX

#include "mpl/shape.hpp"
#include "mpl/slice.hpp"
#include "mpl/virtual_primary_template.hpp"

#define TRAITS_DECLARE0(X)          \
    template <typename _TensorLike> \
    struct X<flatten_view<_TensorLike>>;

#define TRAITS_DECLARE1(X)          \
    template <typename _TensorLike> \
    struct X<const_flatten_view<_TensorLike>>;

#define TRAITS_DECLARE(X) \
    TRAITS_DECLARE0(X)    \
    TRAITS_DECLARE1(X)

namespace cpie::mpl
{
    namespace views
    {
        /*!
        \brief flatten
        \details flatten have same linear address with source tensor like data T
        \ingroup tensor
        \tparam T source tensor like data to view
        */
        template <typename T>
        class flatten_view;

        /*!
        \brief const_flatten only for read
        \details flatten have same linear address with source tensor like data T
        \ingroup tensor
        \tparam T source tensor like data to view
        */
        template <typename T>
        class const_flatten_view;

        struct make_flatten
        {
            template <typename _TensorLike>
            constexpr static auto make_view(_TensorLike &v);
        };

        struct make_const_flatten
        {
            template <typename _TensorLike>
            constexpr static auto make_view(const _TensorLike &v);
        };
    } // namespace views

    template <typename _TensorLike>
        requires(!is_const_v<_TensorLike>)
    constexpr auto flatten(_TensorLike &v);

    template <typename _TensorLike>
    constexpr auto cflatten(const _TensorLike &v);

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

        template <typename T, t_dimension K>
        struct access<flatten_view<T>, K>;

        template <typename T, t_dimension K>
        struct access<const_flatten_view<T>, K>;

    } // namespace traits
}

#undef TRAITS_DECLARE0
#undef TRAITS_DECLARE1
#undef TRAITS_DECLARE

#endif // CPIE_MPL_TENSOR_VIEWS_FLATTEN_HXX