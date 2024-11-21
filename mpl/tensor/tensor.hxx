
#ifndef CPIE_MLP_TENSOR_TENSOR_HXX
#define CPIE_MLP_TENSOR_TENSOR_HXX

#include "mpl/common_defines.hxx"
#include "mpl/virtual_primary_template.hpp"
#include "mpl/core/shape.hpp"
#include "mpl/mem_order.hpp"
#include "TENSOR_DECLARE.HXX"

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
        \tparam Shape 数据维度
        \tparam mem_order row_major or col_major(opengl)
        */
        template <typename Data_Type, typename Shape, mem_order Order = mem_order::col_major>
        class Tensor;

        template <typename Data_Type, mem_order Order, t_dimension... Dim>
        class Tensor<Data_Type, shape_idx::shape<Dim...>, Order>;

        namespace traits
        {
            CPIE_EXP_TRAITS_DECLARE_KS_ONLY(
                CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS3(tensor, CPIE_MACRO_TEMPLATE_ARGS1(Data_Type), CPIE_MACRO_TEMPLATE_ARGS1(Shape), CPIE_MACRO_TEMPLATE_ARGS1(order)),
                CPIE_MACRO_ARG(CPIE_MACRO_TEMPLATE_ARGS_DEC1(Data_Type), CPIE_MACRO_TEMPLATE_ARGS_DEC1(Shape), CPIE_MACRO_TEMPLATE_NONTYPE_ARGS_DEC1(mem_order, order)))

            CPIE_EXP_TRAITS_DECLARE_KS_ONLY(
                CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS3(Tensor, CPIE_MACRO_TEMPLATE_ARGS1(Data_Type), CPIE_MACRO_TEMPLATE_ARGS1(Shape), CPIE_MACRO_TEMPLATE_ARGS1(order)),
                CPIE_MACRO_ARG(CPIE_MACRO_TEMPLATE_ARGS_DEC1(Data_Type), CPIE_MACRO_TEMPLATE_ARGS_DEC1(Shape), CPIE_MACRO_TEMPLATE_NONTYPE_ARGS_DEC1(mem_order, order)))

        } // namespace traits
    } // namespace mpl
} // namespace cpie

// #undef TRAITS_DECLARE0
// #undef TRAITS_DECLARE1
// #undef TRAITS_DECLARE

#endif