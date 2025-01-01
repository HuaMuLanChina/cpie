#ifndef CPIE_MPL_OPERATION_LINALG_MATRIX_HXX
#define CPIE_MPL_OPERATION_LINALG_MATRIX_HXX

#include "mpl/common_defines.hxx"
#include "mpl/virtual_primary_template.hxx"
#include "mpl/tensor/matrix.hxx"

namespace cpie::linalg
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
    _NODISCARD inline constexpr auto matmul(const _Tl &l, const _Tr &r);
} // namespace cpie

namespace cpie
{
    _NODISCARD inline constexpr concepts::PieExp auto x_matmul(concepts::PieMatrixRef auto &&lhs, concepts::PieMatrixRef auto &&rhs);
} // namespace cpie

#endif // CPIE_MPL_OPERATION_LINALG_MATRIX_HXX