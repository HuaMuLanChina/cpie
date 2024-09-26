#ifndef CPIE_MPL_TENSOR_VIEWS_SLICE_VIEW_HXX
#define CPIE_MPL_TENSOR_VIEWS_SLICE_VIEW_HXX

#include "mpl/shape.hpp"
#include "mpl/slice.hpp"
#include "mpl/virtual_primary_template.hpp"

#define TRAITS_DECLARE0(X)                 \
    template <typename T, typename Tslices> \
    struct X<slice_view<T, Tslices>>;

#define TRAITS_DECLARE1(X)                 \
    template <typename T, typename Tslices> \
    struct X<const_slice_view<T, Tslices>>;

#define TRAITS_DECLARE(X) \
    TRAITS_DECLARE0(X)    \
    TRAITS_DECLARE1(X)

namespace cpie
{
    namespace mpl
    {
        namespace views
        {
            template <typename T, typename Tslices>
                requires(dimension_t<T>::size() == Tslices::size())
            class slice_view;

            template <typename T, typename Tslices>
                requires(dimension_t<T>::size() == Tslices::size())
            class const_slice_view;
        } // namespace views

        namespace traits
        {
            using namespace views;

            TRAITS_DECLARE(is_const)
            TRAITS_DECLARE(is_contiguous)
            TRAITS_DECLARE(is_view)
            TRAITS_DECLARE(is_const_view)
            TRAITS_DECLARE(dimension)
            TRAITS_DECLARE(tag)
            TRAITS_DECLARE(data_type)
            TRAITS_DECLARE(coords_type)
            TRAITS_DECLARE(coords_sys)
            TRAITS_DECLARE(type_name)
            TRAITS_DECLARE(repr)

            template <typename T, typename Tslices, t_dimension... K>
            struct access<slice_view<T, Tslices>, K...>;

            template <typename T, typename Tslices, t_dimension... K>
            struct access<const_slice_view<T, Tslices>, K...>;
            
        } // namespace traits
    }
}

#undef TRAITS_DECLARE0
#undef TRAITS_DECLARE1
#undef TRAITS_DECLARE

#endif//CPIE_MPL_TENSOR_VIEWS_SLICE_VIEW_HXX