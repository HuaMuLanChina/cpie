
#ifndef CPIE_MLP_TENSOR_TENSOR_HXX
#define CPIE_MLP_TENSOR_TENSOR_HXX

#include "mpl/mpl_common_defines.hpp"
#include "mpl/virtual_primary_template.hpp"
#include "mpl/shape.hpp"
#include "mpl/mem_order.hpp"

#define TRAITS_DECLARE0(X)                                           \
    template <typename Data_Type, typename Shape, mem_order order> \
    struct X<tensor<Data_Type, Shape, order>>;

#define TRAITS_DECLARE1(X)                                           \
    template <typename Data_Type, typename Shape, mem_order order> \
    struct X<Tensor<Data_Type, Shape, order>>;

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
        \tparam Data_Type 数据类型
        \tparam Shape 数据维度
        \tparam mem_order row_major or col_major(opengl)
        */
        template <typename Data_Type, typename Shape, mem_order Order = mem_order::col_major>
        class tensor;

        template <typename Data_Type, mem_order Order, t_dimension... Dim>
        class tensor<Data_Type, shape_idx::shape<Dim...>, Order>;

        /*!
        \brief Tensor construct use pointer may allocate on heap;
        \details 多维表示.
        \ingroup tensor
        \tparam Data_Type 数据类型
        \tparam Coords_Sys 坐标类型 example cs::cartesian
        \tparam Shape 数据维度
        \tparam mem_order row_major or col_major(opengl)
        */
        template <typename Data_Type, typename Shape, mem_order Order = mem_order::col_major>
        class Tensor;

        template <typename Data_Type, mem_order Order, t_dimension... Dim>
        class Tensor<Data_Type, shape_idx::shape<Dim...>, Order>;

        namespace traits
        {
            TRAITS_DECLARE(is_const)
            TRAITS_DECLARE(is_contiguous)
            TRAITS_DECLARE(is_view)
            TRAITS_DECLARE(dimension)
            TRAITS_DECLARE(tag)
            TRAITS_DECLARE(my_type)
            TRAITS_DECLARE(data_type)
            TRAITS_DECLARE(type_name)
            TRAITS_DECLARE(repr)

            template <typename Data_Type, typename Shape, mem_order order, t_dimension... K>
            struct access<tensor<Data_Type, Shape, order>, K...>;

            template <typename Data_Type, typename Shape, mem_order order, t_dimension... K>
            struct access<Tensor<Data_Type, Shape, order>, K...>;

        } // namespace traits
    } // namespace mpl
} // namespace cpie

#undef TRAITS_DECLARE0
#undef TRAITS_DECLARE1
#undef TRAITS_DECLARE

#endif