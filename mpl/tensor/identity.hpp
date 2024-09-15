#ifndef PIE_GEOMETRY_MLP_TENSOR_IDENTITY_HPP
#define PIE_GEOMETRY_MLP_TENSOR_IDENTITY_HPP

namespace cpie
{
    namespace mpl
    {
        /*!
        \brief tensor identity
        \ingroup geometry
        \tparam D 维数
        \tparam rank=2 默认2轴为矩阵 identity矩阵
        \tparam Coords_Type 数据类型
        \tparam Coords_Sys 坐标类型 example cs::cartesian
        */
        template <t_dimension D, t_dimension rank = 2, typename Coords_Type, typename Coords_Sys = cs::cartesian>
        constexpr auto identity(Coords_Type value = 1.0f);
    }
}

#include "identity.inl"
#endif