#ifndef CPIE_MPL_TENSOR_VIEWS_SLICE_VIEW_HXX
#define CPIE_MPL_TENSOR_VIEWS_SLICE_VIEW_HXX

#include "mpl/shape.hpp"
#include "mpl/slice.hpp"
#include "mpl/virtual_primary_template.hpp"
#include "mpl/tensor/TENSOR_DECLARE.hxx"

// #define TRAITS_DECLARE0(X)                  \
//     template <typename T, typename Tslices> \
//     struct X<slice_view<T, Tslices>>;

// #define TRAITS_DECLARE1(X)                  \
//     template <typename T, typename Tslices> \
//     struct X<const_slice_view<T, Tslices>>;

// #define TRAITS_DECLARE(X) \
//     TRAITS_DECLARE0(X)    \
//     TRAITS_DECLARE1(X)

namespace cpie
{
    namespace mpl
    {
        namespace views
        {
            template <typename T, typename _TslicesList>
                requires(dimension_t<T>::size() == _TslicesList::size())
            class slice_view;

            template <typename T, typename _TslicesList>
                requires(dimension_t<T>::size() == _TslicesList::size())
            class const_slice_view;

            struct make_slice
            {
                template <typename _TslicesList, typename _TensorLike>
                constexpr static auto make_view(_TensorLike &t);
            };

            struct make_const_slice
            {
                template <typename _TslicesList, typename _TensorLike>
                constexpr static auto make_view(const _TensorLike &t);
            };
        } // namespace views

        template <typename _TslicesList, typename _TensorLike>
            requires(!is_const_v<_TensorLike>)
        constexpr auto slice(_TensorLike &v);

        template <typename _TslicesList, typename _TensorLike>
        constexpr auto cslice(const _TensorLike &v);

        namespace traits
        {
            using namespace views;

            CPIE_VIEW_TRAITS_DECLARE_KS_T2(slice_view,_TensorLike,_TslicesList)
            // TRAITS_DECLARE(is_const)
            // TRAITS_DECLARE(is_contiguous)
            // TRAITS_DECLARE(is_view)
            // TRAITS_DECLARE(dimension)
            // TRAITS_DECLARE(value_type)
            // TRAITS_DECLARE(type_name)
            // TRAITS_DECLARE(repr)

            // template <typename T, typename Tslices, t_dimension... K>
            // struct access<slice_view<T, Tslices>, K...>;

            // template <typename T, typename Tslices, t_dimension... K>
            // struct access<const_slice_view<T, Tslices>, K...>;

        } // namespace traits
    }
}

// #undef TRAITS_DECLARE0
// #undef TRAITS_DECLARE1
// #undef TRAITS_DECLARE

#endif // CPIE_MPL_TENSOR_VIEWS_SLICE_VIEW_HXX