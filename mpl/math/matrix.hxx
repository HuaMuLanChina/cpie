#ifndef CPIE_MPL_MATH_MATRIX_HXX
#define CPIE_MPL_MATH_MATRIX_HXX

#include "mpl/mpl_common_defines.hpp"
#include "mpl/virtual_primary_template.hpp"
#include "mpl/matrix.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace math
        {
            /*!
            \brief 矩阵乘法
            \details matrix@matrix like(A,B)@(B,C) = (A,C)   matrix@vec (A,B)@(B) = (A)
            \ingroup matrix
            \tparam _Tl
            \tparam _Tr
            */
            template <typename _Tl, typename _Tr>
                requires shape_idx::is_shape_can_do_matrix_mult_v<dimension_t<_Tl>, dimension_t<_Tr>>
            inline constexpr auto matrix_multiply(const _Tl &l, const _Tr &r);

            /*!
            \brief building translation matrix
            \details
            \ingroup matrix
            \tparam _T4x4 shape<4,4>的数据类型
            \tparam _T4 shape<4>的数据类型
            */
            template <concepts::PieMatrix4x4 _T4x4, concepts::PieVec4 _T4>
            inline constexpr auto translate(const _T4x4 &m, const _T4 &t);

            /*!
            \brief building translation matrix from a transform m and a translation t
            \details
            \ingroup matrix
            \tparam _T4x4 shape<4,4>的数据类型
            \tparam _T3 shape<3>的数据类型
            \param m transform in use
            \param v3 translation vector
            */
            template <concepts::PieMatrix4x4 _T4x4, concepts::PieVec3 _T3>
            inline constexpr auto translate(const _T4x4 &m, const _T3 &v3);

            /*!
            \brief building rotation matrix
            \details I + (sin)S + (1-cos)S**2
              I                          S                                       S**2
            1,0,0                0,-axis[2],axis[1]      -axis[1]**2-axis[2]**2,axis[0]axis[1],axis[0]axis[2]
            0,1,0                axis[2],0,-axis[0]      axis[0]*axis[1],-axis[0]**2-axis[2]**2,axis[1]axis[2]
            0,0,1                -axis[1],axis[0],0      axis[0]*axis[2],axis[1]axis[2],-axis[0]**2-axis[1]**2

            cos+axis[0]**2(1-cos),-sin*aixs[2]+(1-cos)*aixs[0]*axis[1], sin*axis[1]+(1-cos)*axis[0]*axis[2]
            sin*axis[2]+(1-cos)*axis[0]*axis[1], cos+axis[1]**2*(1-cos), -sin*axis[0]+(1-cos)*axis[1]*axis[2]
            -sin*axis[1]+(1-cos)*axis[0]*axis[2], sin*axis[0]+(1-cos)*axis[1]*axis[2],cos+axis[2]**2*(1-cos)
            \ingroup matrix
            \tparam _Tv3 shape<3>
            \tparam _T
            \param axis 旋转轴
            \param radian  角度
            */
            template <concepts::PieVec3 _Tv3, concepts::Arithmetic _T>
            inline constexpr auto rotation_from_axis(const _Tv3 &axis, const _T &radian);
        } // namespace math
    } // namespace mpl
} // namespace cpie

#endif//CPIE_MPL_MATH_MATRIX_HXX