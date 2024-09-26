#ifndef CPIE_MPL_TENSOR_VIEWS_SHAPE_VIEW_HXX
#define CPIE_MPL_TENSOR_VIEWS_SHAPE_VIEW_HXX

#include "mpl/shape.hpp"
#include "mpl/slice.hpp"
#include "mpl/virtual_primary_template.hpp"

#define TRAITS_DECLARE0(X)                 \
    template <typename T, typename Tshape> \
    struct X<shape_view<T, Tshape>>;

#define TRAITS_DECLARE1(X)                 \
    template <typename T, typename Tshape> \
    struct X<const_shape_view<T, Tshape>>;

#define TRAITS_DECLARE(X) \
    TRAITS_DECLARE0(X)    \
    TRAITS_DECLARE1(X)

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

            template <typename T, typename Tshape, t_dimension... K>
            struct access<shape_view<T, Tshape>, K...>;

            template <typename T, typename Tshape, t_dimension... K>
            struct access<const_shape_view<T, Tshape>, K...>;

            
        } // namespace traits
    }
}

#undef TRAITS_DECLARE0
#undef TRAITS_DECLARE1
#undef TRAITS_DECLARE

#endif // CPIE_MPL_TENSOR_VIEWS_SHAPE_VIEW_HXX