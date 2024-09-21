#ifndef CPIE_MPL_TENSOR_VIEWS_SLICE_VIEW_HXX
#define CPIE_MPL_TENSOR_VIEWS_SLICE_VIEW_HXX

#include "mpl/shape.hpp"
#include "mpl/slice.hpp"
#include "mpl/virtual_primary_template.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace views
        {
            template <typename T, typename slices>
                requires(dimension_t<T>::size() == slices::size())
            class slice_view;

            template <typename T, typename slices>
                requires(dimension_t<T>::size() == slices::size())
            class const_slice_view;
        } // namespace views

        namespace traits
        {
            using namespace views;

            template <typename T, typename slices>
            struct dimension<slice_view<T, slices>>;

            template <typename T, typename slices>
            struct dimension<const_slice_view<T, slices>>;

            template <typename T, typename slices, t_dimension... K>
            struct access<slice_view<T, slices>, K...>;

            template <typename T, typename slices, t_dimension... K>
            struct access<const_slice_view<T, slices>, K...>;

            template <typename T, typename slices>
            struct tag<slice_view<T, slices>>;

            template <typename T, typename slices>
            struct tag<const_slice_view<T, slices>>;

            template <typename T, typename slices>
            struct data_type<slice_view<T, slices>>;

            template <typename T, typename slices>
            struct data_type<const_slice_view<T, slices>>;

            template <typename T, typename slices>
            struct coords_type<slice_view<T, slices>>;

            template <typename T, typename slices>
            struct coords_type<const_slice_view<T, slices>>;

            template <typename T, typename slices>
            struct coords_sys<slice_view<T, slices>>;

            template <typename T, typename slices>
            struct coords_sys<const_slice_view<T, slices>>;

            template <typename T, typename slices>
            struct type_name<slice_view<T, slices>>;

            template <typename T, typename slices>
            struct type_name<const_slice_view<T, slices>>;

            template <typename T, typename slices>
            struct repr<slice_view<T, slices>>;

            template <typename T, typename slices>
            struct repr<const_slice_view<T, slices>>;
        } // namespace traits
    }
}

#endif//CPIE_MPL_TENSOR_VIEWS_SLICE_VIEW_HXX