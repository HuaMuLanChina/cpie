
#ifndef CPIE_MLP_TENSOR_TENSOR_HXX
#define CPIE_MLP_TENSOR_TENSOR_HXX

#include "mpl/mpl_common_defines.hpp"
#include "mpl/virtual_primary_template.hpp"
#include "mpl/shape.hpp"
#include "mpl/mem_order.hpp"

#define TRAITS_DECLARE0(X)                                                                \
    template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order> \
    struct X<tensor<Coords_Type, Shape, Coords_Sys, order>>;

#define TRAITS_DECLARE1(X)                                                                \
    template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order> \
    struct X<Tensor<Coords_Type, Shape, Coords_Sys, order>>;

#define TRAITS_DECLARE(X) \
    TRAITS_DECLARE0(X)    \
    TRAITS_DECLARE1(X)

namespace cpie
{
    namespace mpl
    {
        /*!
        \brief tensor stack allocated.
        \details 多维表示.
        \ingroup tensor
        \tparam Coords_Type 数据类型
        \tparam Coords_Sys 坐标类型 example cs::cartesian
        \tparam Shape 数据维度
        \tparam mem_order row_major or col_major(opengl)
        */
        template <typename Coords_Type, typename Shape, typename Coords_Sys = cs::cartesian, mem_order Order = mem_order::col_major>
        class tensor;

        template <typename Coords_Type, typename Coords_Sys, mem_order Order, t_dimension... Dim>
        class tensor<Coords_Type, shape_idx::shape<Dim...>, Coords_Sys, Order>;

        /*!
        \brief Tensor construct use pointer may allocate on heap;
        \details 多维表示.
        \ingroup tensor
        \tparam Coords_Type 数据类型
        \tparam Coords_Sys 坐标类型 example cs::cartesian
        \tparam Shape 数据维度
        \tparam mem_order row_major or col_major(opengl)
        */
        template <typename Coords_Type, typename Shape, typename Coords_Sys = cs::cartesian, mem_order Order = mem_order::col_major>
        class Tensor;

        template <typename Coords_Type, typename Coords_Sys, mem_order Order, t_dimension... Dim>
        class Tensor<Coords_Type, shape_idx::shape<Dim...>, Coords_Sys, Order>;

        namespace traits
        {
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

            template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order, typename NewShape>
            struct shape_replacement<tensor<Coords_Type, Shape, Coords_Sys, order>, NewShape>;

            template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order, typename NewShape>
            struct shape_replacement<Tensor<Coords_Type, Shape, Coords_Sys, order>, NewShape>;

            template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order, t_dimension... K>
            struct access<tensor<Coords_Type, Shape, Coords_Sys, order>, K...>;

            template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order, t_dimension... K>
            struct access<Tensor<Coords_Type, Shape, Coords_Sys, order>, K...>;
            
        } // namespace traits
    } // namespace mpl
} // namespace cpie

#undef TRAITS_DECLARE0
#undef TRAITS_DECLARE1
#undef TRAITS_DECLARE

#endif