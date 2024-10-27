#ifndef CPIE_MPL_TENSOR_VIEWS_SHAPE_VIEW_HXX
#define CPIE_MPL_TENSOR_VIEWS_SHAPE_VIEW_HXX

#include "mpl/shape.hpp"
#include "mpl/slice.hpp"
#include "mpl/virtual_primary_template.hpp"
#include "mpl/tensor/TENSOR_DECLARE.HXX"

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
            \tparam _TensorLike source tensor like data to view
            \tparam _Tshape new shape
            */
            template <concepts::PieTensorLike _TensorLike, concepts::PieShape _Tshape>
                requires(shape_idx::prod_v<dimension_t<_TensorLike>> == shape_idx::prod_v<_Tshape>)
            class shape_view;

            /*!
            \brief const_shape_view only for read
            \details shape_view have same linear address with source tensor like data T
            \ingroup tensor
            \tparam _TensorLike source tensor like data to view
            \tparam _Tshape new shape
            */
            template <concepts::PieTensorLike _TensorLike, concepts::PieShape _Tshape>
                requires(shape_idx::prod_v<dimension_t<_TensorLike>> == shape_idx::prod_v<_Tshape>)
            class const_shape_view;

            struct make_reshape
            {
                template <typename _Tshape, typename _TensorLike>
                constexpr static auto make_view(_TensorLike &v);
            };

            struct make_const_reshape
            {
                template <typename _Tshape, typename _TensorLike>
                constexpr static auto make_view(const _TensorLike &v);
            };
        } // namespace views

        template <concepts::PieShape _Tshape, concepts::PieTensorLike _TensorLike>
        constexpr auto v_reshape(_TensorLike &v);

        // TODO
        template <t_dimension... Indices, concepts::PieTensorLike _TensorLike>
        constexpr auto v_reshape(_TensorLike &v);

        template <concepts::PieShape _Tshape, concepts::PieTensorLike _TensorLike>
        constexpr auto cv_reshape(const _TensorLike &v);

        // TODO
        template <t_dimension... Indices, concepts::PieTensorLike _TensorLike>
        constexpr auto cv_reshape(const _TensorLike &v);

        namespace traits
        {
            using views::const_shape_view;
            using views::shape_view;

            CPIE_VIEW_TRAITS_DECLARE_KS_T2(shape_view, _TensorLike, _Tshape)

        } // namespace traits
    }
}

#endif // CPIE_MPL_TENSOR_VIEWS_SHAPE_VIEW_HXX