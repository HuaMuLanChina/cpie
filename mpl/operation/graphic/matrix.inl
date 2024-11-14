#include "mpl/virtual_primary_template.hpp"
#include "mpl/operation/linalg/matrix.hpp"

namespace cpie::mpl::graphic
{
    /*!
    \brief building translation matrix
    \details
    \ingroup matrix
    \tparam _T4x4 shape<4,4>的数据类型
    \tparam _T4 shape<4>的数据类型
    */
    template <concepts::PieMatrix4x4 _T4x4, concepts::PieVec4 _T4>
    inline constexpr auto translate(const _T4x4 &m, const _T4 &t)
    {
        using namespace views::shape_slc;
        using Data_Type_mat = value_type_t<_T4x4>;
        using Data_Type_vec = value_type_t<_T4>;
        using compute_type = std::common_type_t<Data_Type_mat, Data_Type_vec>;
        using result_type = mat4x4<compute_type>;
        result_type result{m};
        auto rcol3 = _v_slice<_lranges<_lrange1<3>, _lrange2<0, 4>>>(result);
        alg::inplace_element_wise_op<functional::binary::pick_2nd>(rcol3, linalg::matrix_multiply(m, t));
        return result_type{result};
    }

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
    inline constexpr auto translate(const _T4x4 &m, const _T3 &v3)
    {
        using namespace views::shape_slc;
        using Data_Type_mat = value_type_t<_T4x4>;
        using Data_Type_vec = value_type_t<_T3>;
        using compute_type = std::common_type_t<Data_Type_mat, Data_Type_vec>;
        using result_type = mat4x4<compute_type>;
        vec<Data_Type_vec, 4> v4({_get<0>(v3), _get<1>(v3), _get<2>(v3), 1});
        return translate(m, v4);
    }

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
    template <concepts::PieVec3 _Tv3, concepts::PieArithmetic _T>
    inline constexpr auto rotation_from_axis(const _Tv3 &axis, const _T &radian)
    {
        using Data_Type = std::common_type_t<value_type_t<_Tv3>, _T>;
        using result_type = mat3x3<Data_Type>;
        Data_Type s = sin(radian);
        Data_Type c = cos(radian);
        Data_Type l_c = 1 - c;
        // result_type result = identity<3>(1.0f);
        result_type result;
        alg::inplace_element_wise_op<functional::binary::pick_2nd>(result, x_identity<float, 3, 3>());
        _set<0, 0>(result, c + l_c * (_get<0>(axis) * _get<0>(axis)));
        _set<0, 1>(result, l_c * _get<0>(axis) * _get<1>(axis) - s * _get<2>(axis));
        _set<0, 2>(result, s * _get<1>(axis) + l_c * _get<0>(axis) * _get<2>(axis));

        _set<1, 0>(result, s * _get<2>(axis) + l_c * _get<0>(axis) * _get<1>(axis));
        _set<1, 1>(result, c + l_c * (_get<1>(axis) * _get<1>(axis)));
        _set<1, 2>(result, l_c * _get<1>(axis) * _get<2>(axis) - s * _get<0>(axis));

        _set<2, 0>(result, l_c * _get<0>(axis) * _get<2>(axis) - s * _get<1>(axis));
        _set<2, 1>(result, s * _get<0>(axis) + l_c * _get<1>(axis) * _get<2>(axis));
        _set<2, 2>(result, c + l_c * (_get<2>(axis) * _get<2>(axis)));
        return result_type{result};
    }
}