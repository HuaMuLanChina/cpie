#ifndef CPIE_MPL_TENSOR_VIEWS_SHAPE_VIEW_HXX
#define CPIE_MPL_TENSOR_VIEWS_SHAPE_VIEW_HXX

#include "mpl/core/shape.hpp"
#include "mpl/core/slice.hpp"
#include "mpl/virtual_primary_template.hpp"
#include "mpl/tensor/TENSOR_DECLARE.HXX"
#include "mpl/OPERATOR_PIPES.HXX"

namespace cpie::mpl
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

    } // namespace views

    namespace traits
    {
        using views::const_shape_view;
        using views::shape_view;

        CPIE_VIEW_TRAITS_DECLARE_KS_T2(shape_view, _TensorLike, _Tshape)

    } // namespace traits

    //---------------------------------reshape---------------------------------

    template <concepts::PieShape _Tshape, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto v_reshape(_TensorLike &v);

    template <concepts::PieAshape _Tshape, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto v_Reshape(_TensorLike &v);

    template <t_dimension... Indices, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto v_reshape(_TensorLike &v);

    template <t_aselect... Indices, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto v_Reshape(_TensorLike &v);

    template <concepts::PieShape _Tshape, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto x_reshape(const _TensorLike &v);

    template <concepts::PieAshape _Tshape, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto x_Reshape(const _TensorLike &v);

    template <t_dimension... Indices, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto x_reshape(const _TensorLike &v);

    template <t_aselect... Indices, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto x_Reshape(const _TensorLike &v);

    //---------------------------------expand_dims---------------------------------

    template <concepts::PieAxisSelect _Tselect, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto v_expand_dims(_TensorLike &v);

    template <concepts::PieAxisAselect _Tselect, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto v_Expand_dims(_TensorLike &v);

    template <t_dimension... Indices, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto v_expand_dims(_TensorLike &v);

    template <t_aselect... Indices, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto v_Expand_dims(_TensorLike &v);

    template <concepts::PieAxisSelect _Tselect, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto x_expand_dims(_TensorLike &v);

    template <concepts::PieAxisAselect _Tselect, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto x_Expand_dims(_TensorLike &v);

    template <t_dimension... Indices, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto x_expand_dims(_TensorLike &v);

    template <t_aselect... Indices, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto x_Expand_dims(_TensorLike &v);

    namespace operators::pipes
    {
        CPIE_MPL_PIPES_DEC_XV_O1_WITH_TARGS(reshape,
                                            CPIE_MACRO_ARG(concepts::PieShape _Tshape), CPIE_MACRO_ARG(_Tshape),
                                            CPIE_MACRO_ARG(t_dimension... Indices), CPIE_MACRO_ARG(Indices...))

        CPIE_MPL_PIPES_DEC_XV_O1_WITH_TARGS(Reshape,
                                            CPIE_MACRO_ARG(concepts::PieAshape _Tshape), CPIE_MACRO_ARG(_Tshape),
                                            CPIE_MACRO_ARG(t_aselect... Indices), CPIE_MACRO_ARG(Indices...))

        CPIE_MPL_PIPES_DEC_XV_O1_WITH_TARGS(expand_dims,
                                            CPIE_MACRO_ARG(concepts::PieAxisSelect _Tselect), CPIE_MACRO_ARG(_Tselect),
                                            CPIE_MACRO_ARG(t_dimension... Indices), CPIE_MACRO_ARG(Indices...))

        CPIE_MPL_PIPES_DEC_XV_O1_WITH_TARGS(Expand_dims,
                                            CPIE_MACRO_ARG(concepts::PieAxisAselect _Tselect), CPIE_MACRO_ARG(_Tselect),
                                            CPIE_MACRO_ARG(t_aselect... Indices), CPIE_MACRO_ARG(Indices...))

    } // namespace operators::pipes

}

#endif // CPIE_MPL_TENSOR_VIEWS_SHAPE_VIEW_HXX