#ifndef CPIE_MPL_OPERATION_LINALG_MATRIX_HXX
#define CPIE_MPL_OPERATION_LINALG_MATRIX_HXX

#include "mpl/common_defines.hxx"
#include "mpl/virtual_primary_template.hxx"
#include "mpl/tensor/matrix.hxx"

namespace cpie::mpl::linalg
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

    
} // namespace cpie

#endif // CPIE_MPL_OPERATION_LINALG_MATRIX_HXX