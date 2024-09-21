#ifndef CPIE_MPL_TENSOR_VIEWS_SHAPE_VIEW_HXX
#define CPIE_MPL_TENSOR_VIEWS_SHAPE_VIEW_HXX

#include "mpl/shape.hpp"
#include "mpl/slice.hpp"
#include "mpl/virtual_primary_template.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace views
        {
            /*!
            \brief shape_view
            \details shape_view have same linear address with source tensor like data T
            \ingroup tensor
            \tparam T source tensor like data to view
            \tparam Tshape new shape
            */
            template <typename T, typename Tshape>
                requires(shape_idx::prod_v<dimension_t<T>> == shape_idx::prod_v<Tshape>)
            class shape_view;

            /*!
            \brief const_shape_view only for read
            \details shape_view have same linear address with source tensor like data T
            \ingroup tensor
            \tparam T source tensor like data to view
            \tparam Tshape new shape
            */
            template <typename T, typename Tshape>
                requires(shape_idx::prod_v<dimension_t<T>> == shape_idx::prod_v<Tshape>)
            class const_shape_view;
        } // namespace views

        namespace traits
        {
            using namespace views;

            template <typename T, typename Tshape>
            struct dimension<shape_view<T, Tshape>>;

            template <typename T, typename Tshape>
            struct dimension<const_shape_view<T, Tshape>>;

            template <typename T, typename Tshape, t_dimension... K>
            struct access<shape_view<T, Tshape>, K...>;

            template <typename T, typename Tshape, t_dimension... K>
            struct access<const_shape_view<T, Tshape>, K...>;

            template <typename T, typename Tshape>
            struct tag<shape_view<T, Tshape>>;

            template <typename T, typename Tshape>
            struct tag<const_shape_view<T, Tshape>>;

            template <typename T, typename Tshape>
            struct data_type<shape_view<T, Tshape>>;

            template <typename T, typename Tshape>
            struct data_type<const_shape_view<T, Tshape>>;

            template <typename T, typename Tshape>
            struct coords_type<shape_view<T, Tshape>>;

            template <typename T, typename Tshape>
            struct coords_type<const_shape_view<T, Tshape>>;

            template <typename T, typename Tshape>
            struct coords_sys<shape_view<T, Tshape>>;

            template <typename T, typename Tshape>
            struct coords_sys<const_shape_view<T, Tshape>>;

            template <typename T, typename Tshape>
            struct type_name<shape_view<T, Tshape>>;

            template <typename T, typename Tshape>
            struct type_name<const_shape_view<T, Tshape>>;

            template <typename T, typename Tshape>
            struct repr<shape_view<T, Tshape>>;

            template <typename T, typename Tshape>
            struct repr<const_shape_view<T, Tshape>>;
        } // namespace traits
    }
}

#endif//CPIE_MPL_TENSOR_VIEWS_SHAPE_VIEW_HXX