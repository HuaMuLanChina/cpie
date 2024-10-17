#ifndef CPIE_MPL_TENSOR_VIEWS_CONCATENATE_HXX
#define CPIE_MPL_TENSOR_VIEWS_CONCATENATE_HXX

#include "mpl/virtual_primary_template.hpp"

#define TRAITS_DECLARE0(X)                                  \
    template <typename _TensorLike0, typename _TensorLike1> \
    struct X<concatenate<_TensorLike0, _TensorLike1>>;

#define TRAITS_DECLARE1(X)                                  \
    template <typename _TensorLike0, typename _TensorLike1> \
    struct X<const_concatenate<_TensorLike0, _TensorLike1>>;

#define TRAITS_DECLARE(X) \
    TRAITS_DECLARE0(X)    \
    TRAITS_DECLARE1(X)

namespace cpie::mpl
{
    namespace views
    {
        template <typename _TensorLike0, typename _TensorLike1>
        class concatenate;

        template <typename _TensorLike0, typename _TensorLike1>
        class const_concatenate;

        struct make_concatenate
        {
            template <typename _TensorLike0, typename _TensorLike1>
            constexpr static auto make_view(_TensorLike0 &, _TensorLike1 &);
        };

        struct make_const_concatenate
        {
            template <typename _TensorLike0, typename _TensorLike1>
            constexpr static auto make_view(const _TensorLike0 &, const _TensorLike1 &);
        };
    } // namespace views

    template <typename _TensorLike0, typename _TensorLike1>
        requires(!is_const_v<_TensorLike0> && !is_const_v<_TensorLike1>)
    constexpr auto concat(_TensorLike0 &, _TensorLike1 &);

    template <typename _TensorLike0, typename _TensorLike1>
    constexpr auto cconcat(const _TensorLike0 &, const _TensorLike1 &);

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

        template <typename _TensorLike0, typename _TensorLike1, t_dimension... K>
        struct access<concatenate<_TensorLike0, _TensorLike1>, K...>;

        template <typename _TensorLike0, typename _TensorLike1, t_dimension... K>
        struct access<const_concatenate<_TensorLike0, _TensorLike1>, K...>;
    } // namespace traits
} // namespace cpie::mpl

#undef TRAITS_DECLARE0
#undef TRAITS_DECLARE1
#undef TRAITS_DECLARE

#endif