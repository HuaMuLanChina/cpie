#ifndef CPIE_MPL_OPERATION_CGRAPH_MATRIX_HXX
#define CPIE_MPL_OPERATION_CGRAPH_MATRIX_HXX

#include "mpl/common_defines.hxx"
#include "mpl/virtual_primary_template.hxx"
#include "mpl/operation/linalg/matrix.hxx"

namespace cpie::graphic
{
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
  \return shape<3,3> tensor
  */
  template <concepts::PieVec3 _Tv3, concepts::PieArithmetic _T>
  inline constexpr auto rotation_from_axis(const _Tv3 &axis, const _T &radian);

  /*!
  \ingroup matrix
  \tparam _T3x3 PieMatrix3x3
  \param rotation 旋转matrix
  \return vec4 = axis(vec3) + angel
  */
  template <concepts::PieMatrix3x3 _T3x3>
  constexpr auto axis_from_rotation(const _T3x3 &rotation);

  /*!
  \ingroup matrix
  \tparam _T4x4 PieMatrix4x4
  \param rotation 旋转matrix
  \return vec4 = axis(vec3) + angel
  */
  template <concepts::PieMatrix4x4 _T4x4>
  constexpr auto axis_from_rotation(const _T4x4 &rotation);

  /*!
  \brief building rotation matrix
  \details
  \ingroup matrix
  \tparam _T rotation angle
  */
  template<concepts::PieArithmetic _T>
  constexpr auto rotation2D(const _T &radian);

  /*!
  \brief building rotation matrix
  \details
  \ingroup matrix
  \tparam _T rotation angle
  */
  template<concepts::PieArithmetic _T>
  constexpr auto rotationX(const _T &radian);

  /*!
  \brief building rotation matrix
  \details
  \ingroup matrix
  \tparam _T rotation angle
  */
  template<concepts::PieArithmetic _T>
  constexpr auto rotationY(const _T &radian);

  /*!
  \brief building rotation matrix
  \details
  \ingroup matrix
  \tparam _T rotation angle
  */
  template<concepts::PieArithmetic _T>
  constexpr auto rotationZ(const _T &radian);
}

#endif // CPIE_MPL_OPERATION_CGRAPH_MATRIX_HXX