#include "mpl/virtual_primary_template.hpp"
#include "mpl/operation/linalg/matrix.hpp"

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
    inline constexpr auto translate(const _T4x4 &m, const _T4 &t)
    {
        using namespace views::shape_slc;
        using Data_Type_mat = value_type_t<_T4x4>;
        using Data_Type_vec = value_type_t<_T4>;
        using compute_type = std::common_type_t<Data_Type_mat, Data_Type_vec>;
        using result_type = make_tensor_like_t<compute_type, shape_idx::shape<4, 4>>;
        result_type result{m};
        auto rcol3 = v_slice<_lranges<_lrange1<3>, _lrange0>>(result);
        alg::inplace_element_wise_op<functional::binary::pick_2nd>(rcol3, linalg::matmul(m, t));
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
        using result_type = make_tensor_like_t<compute_type, shape_idx::shape<4, 4>>;
        vec<Data_Type_vec, 4> v4({get<0>(v3), get<1>(v3), get<2>(v3), 1});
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
    \param axis 旋转轴 normalized vector
    \param radian  角度
    \return shape<3,3> tensor
    */
    template <concepts::PieVec3 _Tv3, concepts::PieArithmetic _T>
    inline constexpr auto rotation_from_axis(const _Tv3 &axis, const _T &radian)
    {
        using Data_Type = std::common_type_t<value_type_t<_Tv3>, _T>;
        using result_type = make_tensor_like_t<Data_Type, shape_idx::shape<3, 3>>;
        Data_Type s = sin(radian);
        Data_Type c = cos(radian);
        Data_Type l_c = 1 - c;
        result_type result;
        alg::inplace_element_wise_op<functional::binary::pick_2nd>(result, x_identity<float, 3, 3>());
        set<0, 0>(result, c + l_c * (get<0>(axis) * get<0>(axis)));
        set<0, 1>(result, l_c * get<0>(axis) * get<1>(axis) - s * get<2>(axis));
        set<0, 2>(result, s * get<1>(axis) + l_c * get<0>(axis) * get<2>(axis));

        set<1, 0>(result, s * get<2>(axis) + l_c * get<0>(axis) * get<1>(axis));
        set<1, 1>(result, c + l_c * (get<1>(axis) * get<1>(axis)));
        set<1, 2>(result, l_c * get<1>(axis) * get<2>(axis) - s * get<0>(axis));

        set<2, 0>(result, l_c * get<0>(axis) * get<2>(axis) - s * get<1>(axis));
        set<2, 1>(result, s * get<0>(axis) + l_c * get<1>(axis) * get<2>(axis));
        set<2, 2>(result, c + l_c * (get<2>(axis) * get<2>(axis)));
        return result_type{result};
    }

    template <concepts::PieMatrix3x3 _T3x3>
    constexpr auto axis_from_rotation(const _T3x3 &rotation)
    {
        using Data_Type = value_type_t<_T3x3>;
        using result_type = vec<Data_Type, 4>;
        Data_Type th = acos((get<0, 0>(rotation) + get<1, 1>(rotation) + get<2, 2>(rotation) - 1) * Data_Type{0.5});
        Data_Type f = 1 / (2 * sin(th));
        return result_type({f * (get<2, 1>(rotation) - get<1, 2>(rotation)), f * (get<0, 2>(rotation) - get<2, 0>(rotation)), f * (get<1, 0>(rotation) - get<0, 1>(rotation)), th});
    }

    template <concepts::PieMatrix4x4 _T4x4>
    constexpr auto axis_from_rotation(const _T4x4 &rotation)
    {
        using namespace views::shape_slc;
        auto rot3x3 = x_slice<_lranges<_lrange2<0, 3>, _lrange2<0, 3>>>(rotation);
        return axis_from_rotation(rot3x3);
    }

    template <concepts::PieArithmetic _T>
    constexpr auto rotation2D(const _T &radian)
    {
        using Data_Type = _T;
        using result_type = make_tensor_like_t<Data_Type, shape_idx::shape<2, 2>>;
        Data_Type s = sin(radian);
        Data_Type c = cos(radian);
        result_type result;
        set<0, 0>(result, c);
        set<0, 1>(result, -s);
        set<1, 0>(result, s);
        set<1, 1>(result, c);
        return result_type{result};
    }

    template <concepts::PieArithmetic _T>
    constexpr auto rotationX(const _T &radian)
    {
        using Data_Type = _T;
        using result_type = make_tensor_like_t<Data_Type, shape_idx::shape<3, 3>>;
        Data_Type s = sin(radian);
        Data_Type c = cos(radian);
        result_type result{};
        set<1, 0>(result, c);
        set<1, 1>(result, -s);
        set<2, 0>(result, s);
        set<2, 1>(result, c);
        return result_type{result};
    }

    template <concepts::PieArithmetic _T>
    constexpr auto rotationY(const _T &radian)
    {
        using Data_Type = _T;
        using result_type = make_tensor_like_t<Data_Type, shape_idx::shape<3, 3>>;
        Data_Type s = sin(radian);
        Data_Type c = cos(radian);
        result_type result{};
        set<0, 0>(result, c);
        set<0, 1>(result, -s);
        set<2, 0>(result, s);
        set<2, 1>(result, c);
        return result_type{result};
    }

    template <concepts::PieArithmetic _T>
    constexpr auto rotationZ(const _T &radian)
    {
        using Data_Type = _T;
        using result_type = make_tensor_like_t<Data_Type, shape_idx::shape<3, 3>>;
        Data_Type s = sin(radian);
        Data_Type c = cos(radian);
        result_type result{};
        set<0, 0>(result, c);
        set<0, 1>(result, -s);
        set<1, 0>(result, s);
        set<1, 1>(result, c);
        return result_type{result};
    }
}