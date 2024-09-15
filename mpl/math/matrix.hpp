#ifndef PIE_GEOMETRY_MPL_MATH_MATRIX_HPP
#define PIE_GEOMETRY_MPL_MATH_MATRIX_HPP

#include "mpl/mpl_common_defines.hpp"
#include "mpl/virtual_primary_template.hpp"
#include "mpl/concept.hpp"
#include "mpl/matrix.hpp"
#include "mpl/utls/for_range_i.hpp"
#include "mpl/vec.hpp"
#include "mpl/alg.hpp"
#include "mpl/functional.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace math
        {
            namespace details
            {

                template <typename _Tl, typename _Tr>
                struct _matrix_multiply
                {
                    using dim_l = dimension_t<_Tl>;
                    using dim_r = dimension_t<_Tr>;
                    using result_shape = shape_idx::result_shape_of_matrix_multiply<dim_l, dim_r>;
                    using compute_type = std::common_type_t<coords_type_t<_Tl>, coords_type_t<_Tr>>;
                    using result_type = tensor<compute_type, result_shape>;

                    template<concepts::PieMatrix _TmatMxN, concepts::PieVec _TvecN>
                    inline static constexpr result_type result(const _TmatMxN &l, const _TvecN &r)
                    {
                        result_type result{};
                        utls::for_range_i<shape_idx::front_t<dim_l>::value>(
                            [&](auto i)
                            {
                                utls::for_range_i<shape_idx::back_t<dim_l>::value>(
                                    [&](auto j)
                                    {
                                        set<i>(result, (get<i>(result) + get<i, j>(l) * get<j>(r)));
                                    });
                            });
                        return result_type{result};
                    }

                    template<concepts::PieMatrix _TmatMxN, concepts::PieMatrix _TmatNxK>
                    inline static constexpr result_type result(const _TmatMxN &l, const _TmatNxK &r)
                    {
                        result_type result{};
                        utls::for_range_i<shape_idx::back_t<dim_l>::value>(
                            [&](auto n)
                            {
                                utls::for_range_i<shape_idx::front_t<dim_l>::value>(
                                    [&](auto i)
                                    {
                                        utls::for_range_i<shape_idx::back_t<dim_r>::value>(
                                            [&](auto j)
                                            {
                                                auto a = n;
                                                set<i, j>(result, (get<i, j>(result) + get<i, a>(l) * get<a, j>(r)));
                                            });
                                    });
                            });
                        return result_type{result};
                    }
                };
            } // namespace details

            /*!
            \brief 矩阵乘法
            \details matrix@matrix like(A,B)@(B,C) = (A,C)   matrix@vec (A,B)@(B) = (A)
            \ingroup matrix
            \tparam _Tl
            \tparam _Tr
            */
            template <typename _Tl, typename _Tr>
            requires shape_idx::is_shape_can_do_matrix_mult_v<dimension_t<_Tl>, dimension_t<_Tr>>
            inline constexpr auto matrix_multiply(const _Tl &l, const _Tr &r)
            {
                return details::_matrix_multiply<_Tl, _Tr>::result(l, r);
            }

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
                using namespace shape_slc;
                using Coords_Type_mat = coords_type_t<_T4x4>;
                using Coords_Type_vec = coords_type_t<_T4>;
                using compute_type = std::common_type_t<Coords_Type_mat, Coords_Type_vec>;
                using result_type = mat4x4<compute_type>;
                result_type result{m};
                auto rcol3 = result.to_slice<lranges<lrange1<3>, lrange2<0, 4>>>();
                alg::inplace_element_wise_op<functional::binary::assign>(rcol3, matrix_multiply(m, t));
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
                using namespace shape_slc;
                using Coords_Type_mat = coords_type_t<_T4x4>;
                using Coords_Type_vec = coords_type_t<_T3>;
                using compute_type = std::common_type_t<Coords_Type_mat, Coords_Type_vec>;
                using result_type = mat4x4<compute_type>;
                vec<Coords_Type_vec, 4> v4({get<0>(v3), get<1>(v3), get<2>(v3), 1});
                return translate(m,v4);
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
            template <concepts::PieVec3 _Tv3, concepts::Arithmetic _T>
            inline constexpr auto rotation_from_axis(const _Tv3 &axis, const _T &radian)
            {
                using Coords_Type = std::common_type_t<coords_type_t<_Tv3>, _T>;
                using result_type = mat3x3<Coords_Type>;
                Coords_Type s = sin(radian);
                Coords_Type c = cos(radian);
                Coords_Type l_c = 1 - c;
                result_type result = identity<3>(1.0f);
                set<0, 0>(result, c + l_c * (get<0>(axis) * get<0>(axis)));
                set<0, 1>(result,l_c * get<0>(axis) * get<1>(axis) - s * get<2>(axis));
                set<0, 2>(result,s * get<1>(axis) + l_c * get<0>(axis) * get<2>(axis));

                set<1, 0>(result,s * get<2>(axis) + l_c * get<0>(axis) * get<1>(axis));
                set<1, 1>(result,c + l_c * (get<1>(axis) * get<1>(axis)));
                set<1, 2>(result,l_c * get<1>(axis) * get<2>(axis) - s * get<0>(axis));

                set<2, 0>(result,l_c * get<0>(axis) * get<2>(axis) - s * get<1>(axis));
                set<2, 1>(result,s * get<0>(axis) + l_c * get<1>(axis) * get<2>(axis));
                set<2, 2>(result,c + l_c * (get<2>(axis) * get<2>(axis)));
                return result_type{result};
            }
        } // namespace math
    } // namespace mpl
} // namespace cpie

#endif