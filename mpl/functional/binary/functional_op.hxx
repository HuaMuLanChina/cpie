#ifndef CPIE_MPL_FUNCTIONAL_BINARY_FUNCTIONAL_OP_HXX
#define CPIE_MPL_FUNCTIONAL_BINARY_FUNCTIONAL_OP_HXX

#include "mpl/common_defines.hpp"
#include "mpl/common_concepts.hpp"

namespace cpie::mpl::functional::binary
{
    template <typename _Ty, template <typename> class _Tbinary>
    struct flip;

    template <typename _Ty>
    struct pick_1st;

    template <typename _Ty>
    struct pick_2nd;

    template <typename _Ty>
    struct max;

    template <typename _Ty>
    struct min;

    template <typename _Ty>
    struct power;

#pragma region pedicate
    template <typename _Ty>
    struct greater;

    template <typename _Ty>
    struct greater_equal;

    template <typename _Ty>
    struct less;

    template <typename _Ty>
    struct less_equal;

    template <concepts::PieArithmetic _Ty>
    struct equal_to;

    template <concepts::PieArithmetic _Ty>
    struct not_equal_to;

    /*!
    \brief integral ==
    \tparam _Ty
    */
    template <concepts::PieIntegral _Ty>
    struct iequal_to;

    /*!
    \brief integral ==
    \tparam _Ty
    */
    template <concepts::PieIntegral _Ty>
    struct not_iequal_to;

    /*!
    \brief floating point std::abs(_Left - _Right) < std::numeric_limits::epsilon;
    \tparam _Ty
    */
    template <concepts::PieFloating _Ty>
    struct fequal_to;

    /*!
    \brief integral ==
    \tparam _Ty
    */
    template <concepts::PieFloating _Ty>
    struct not_fequal_to;

#pragma endregion logic

#pragma region bit_wise

    template <typename _Ty>
    struct bitwise_left_shift;

    template <typename _Ty>
    struct bitwise_right_shift;

#pragma endregion

    template <typename _Ty>
    struct logical_xor;

    template <typename _Ty>
    struct acc_max_format_str_len;

} // namespace cpie::mpl::functional::binary

#endif // CPIE_MPL_FUNCTIONAL_BINARY_FUNCTIONAL_OP_HXX