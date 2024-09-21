#ifndef CPIE_MLP_TENSOR_TENSOR_HPP
#define CPIE_MLP_TENSOR_TENSOR_HPP

#include "mpl/mpl_common_defines.hpp"
#include "mpl/virtual_primary_template.hpp"
#include "mpl/shape.hpp"

namespace cpie
{
    namespace mpl
    {

        enum class mem_order
        {
            col_major,
            row_major
        };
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
            template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order>
            struct dimension<tensor<Coords_Type, Shape, Coords_Sys, order>>;

            template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order>
            struct dimension<Tensor<Coords_Type, Shape, Coords_Sys, order>>;

            template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order, typename NewShape>
            struct shape_replacement<tensor<Coords_Type, Shape, Coords_Sys, order>, NewShape>;

            template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order, typename NewShape>
            struct shape_replacement<Tensor<Coords_Type, Shape, Coords_Sys, order>, NewShape>;

            template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order, t_dimension... K>
            struct access<tensor<Coords_Type, Shape, Coords_Sys, order>, K...>;

            template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order, t_dimension... K>
            struct access<Tensor<Coords_Type, Shape, Coords_Sys, order>, K...>;

            template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order>
            struct tag<tensor<Coords_Type, Shape, Coords_Sys, order>>;

            template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order>
            struct tag<Tensor<Coords_Type, Shape, Coords_Sys, order>>;

            template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order>
            struct data_type<tensor<Coords_Type, Shape, Coords_Sys, order>>;

            template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order>
            struct data_type<Tensor<Coords_Type, Shape, Coords_Sys, order>>;

            template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order>
            struct coords_type<tensor<Coords_Type, Shape, Coords_Sys, order>>;

            template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order>
            struct coords_type<Tensor<Coords_Type, Shape, Coords_Sys, order>>;

            template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order>
            struct coords_sys<tensor<Coords_Type, Shape, Coords_Sys, order>>;

            template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order>
            struct coords_sys<Tensor<Coords_Type, Shape, Coords_Sys, order>>;

            template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order>
            struct type_name<tensor<Coords_Type, Shape, Coords_Sys, order>>;

            template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order>
            struct type_name<Tensor<Coords_Type, Shape, Coords_Sys, order>>;

            template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order>
            struct repr<tensor<Coords_Type, Shape, Coords_Sys, order>>;

            template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order>
            struct repr<Tensor<Coords_Type, Shape, Coords_Sys, order>>;
        } // namespace traits
    } // namespace mpl
} // namespace cpie

// #ifndef INL_IMPLEMENTATION
// #define INL_IMPLEMENTATION

#include "tensor.inl"

// #endif//INL_IMPLEMENTATION

#endif//CPIE_MLP_TENSOR_TENSOR_HPP