#ifndef PIE_GEOMETRY_MLP_TENSOR_TENSOR_HPP
#define PIE_GEOMETRY_MLP_TENSOR_TENSOR_HPP

#include "mpl/mpl_common_defines.hpp"
#include "virtual_primary_template.hpp"
#include "shape.hpp"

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
        \brief tensor
        \details 多维表示.
        \ingroup geometry
        \tparam Coords_Type 数据类型
        \tparam Coords_Sys 坐标类型 example cs::cartesian
        \tparam Dim 数据维度
        \tparam mem_order row_major or col_major(opengl)
        */
        template <typename Coords_Type, typename Shape, typename Coords_Sys = cs::cartesian, mem_order Order = mem_order::col_major>
        class tensor;

        namespace traits
        {
            template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order>
            struct dimension<tensor<Coords_Type, Shape, Coords_Sys, order>>;

            template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order, typename NewShape>
            struct shape_replacement<tensor<Coords_Type, Shape, Coords_Sys, order>, NewShape>;

            template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order, t_dimension... K>
            struct access<tensor<Coords_Type, Shape, Coords_Sys, order>, K...>;

            template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order>
            struct tag<tensor<Coords_Type, Shape, Coords_Sys, order>>;

            template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order>
            struct data_type<tensor<Coords_Type, Shape, Coords_Sys, order>>;

            template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order>
            struct coords_type<tensor<Coords_Type, Shape, Coords_Sys, order>>;

            template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order>
            struct coords_sys<tensor<Coords_Type, Shape, Coords_Sys, order>>;

            template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order>
            struct type_name<tensor<Coords_Type, Shape, Coords_Sys, order>>;

            template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order>
            struct repr<tensor<Coords_Type, Shape, Coords_Sys, order>>;
        } // namespace traits
    } // namespace mpl
} // namespace cpie

#include "tensor.inl"

#endif