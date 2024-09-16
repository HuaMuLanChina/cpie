#ifndef PIE_GEOMETRY_MPL_TENSOR_SLICE_VIEW_HPP
#define PIE_GEOMETRY_MPL_TENSOR_SLICE_VIEW_HPP

#include "shape.hpp"
#include "slice.hpp"
#include "virtual_primary_template.hpp"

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

            template <typename T, typename slices>
            struct make_slice_view<slice_view<T, slices>>;

            template <typename T, typename slices>
            struct make_slice_view<const_slice_view<T, slices>>;

            template <typename T, typename slices>
            struct make_const_slice_view<const_slice_view<T, slices>>;

            template <typename T, typename slices>
            struct make_reshape_view<slice_view<T, slices>>;

            template <typename T, typename slices>
            struct make_reshape_view<const_slice_view<T, slices>>;

            template <typename T, typename slices>
            struct make_const_reshape_view<const_slice_view<T, slices>>;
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
        } // namespace traits
    }
}

#include "slice_view.inl"

#endif