#ifndef CPIE_MLP_TENSOR_IDENTITY_HXX
#define CPIE_MLP_TENSOR_IDENTITY_HXX

namespace cpie
{
    namespace mpl
    {
        /*!
        \brief tensor identity
        \ingroup geometry
        \tparam D 维数
        \tparam rank=2 默认2轴为矩阵 identity矩阵
        \tparam Data_Type 数据类型
        \tparam Coords_Sys 坐标类型 example cs::cartesian
        */
        template <t_dimension D, t_dimension rank = 2, typename Data_Type>
        constexpr auto identity(Data_Type value = 1.0f);
    }
}

#endif//CPIE_MLP_TENSOR_IDENTITY_HXX