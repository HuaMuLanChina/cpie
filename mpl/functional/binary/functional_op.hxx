#ifndef CPIE_MPL_FUNCTIONAL_BINARY_FUNCTIONAL_OP_HXX
#define CPIE_MPL_FUNCTIONAL_BINARY_FUNCTIONAL_OP_HXX

#include "mpl/common_defines.hxx"
#include "mpl/common_concepts.hxx"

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

    template <concepts::PieFloating _Ty>
    struct isgreater;

    template <typename _Ty>
    struct greater_equal;

    template <concepts::PieFloating _Ty>
    struct isgreaterequal;

    template <typename _Ty>
    struct less;

    template <concepts::PieFloating _Ty>
    struct isless;

    template <typename _Ty>
    struct less_equal;

    template <concepts::PieFloating _Ty>
    struct islessequal;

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

    template <concepts::PieFloating _Ty>
    struct islessgreater;

    template <concepts::PieFloating _Ty>
    struct isunordered;

#pragma endregion logic

#pragma region bit_wise

    template <typename _Ty>
    struct bitwise_left_shift;

    template <typename _Ty>
    struct bitwise_right_shift;

#pragma endregion

    template <typename _Ty>
    struct logical_xor;

#pragma region numeric
#ifdef __cpp_lib_gcd_lcm
    template <typename _Ty>
    struct gcd;

    template <typename _Ty>
    struct lcm;
#endif

#ifdef __cpp_lib_interpolate
    template <typename _Ty>
    struct midpoint;
#endif

#pragma endregion

    template <typename _Ty>
    struct acc_max_format_str_len;

} // namespace cpie::mpl::functional::binary

#endif // CPIE_MPL_FUNCTIONAL_BINARY_FUNCTIONAL_OP_HXX