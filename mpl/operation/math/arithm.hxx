#ifndef CPIE_MPL_OPERATION_MATH_ARITHM_HXX
#define CPIE_MPL_OPERATION_MATH_ARITHM_HXX

#include "mpl/common_defines.hxx"
#include "mpl/virtual_primary_template.hxx"
#include "mpl/concepts.hxx"
#include "mpl/OPERATOR_PIPES.HXX"

namespace cpie::mpl
{
#pragma region Arithmetic
    _NODISCARD inline constexpr concepts::PieExp auto x_add(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs);
    _NODISCARD inline constexpr concepts::PieExp auto x_subtract(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs);
    _NODISCARD inline constexpr concepts::PieExp auto x_multiply(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs);
    _NODISCARD inline constexpr concepts::PieExp auto x_divide(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs);
    _NODISCARD inline constexpr concepts::PieExp auto x_mod(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs);
    _NODISCARD inline constexpr concepts::PieExp auto x_negative(concepts::PieTensorLikeRef auto &&arg);

    // inplace op
    inline constexpr concepts::PieTensorLikeRef auto &i_add(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs);
    inline constexpr concepts::PieTensorLikeRef auto &i_add_m(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs, concepts::PieMask auto &&mask);

    inline constexpr concepts::PieTensorLikeRef auto &i_subtract(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs);
    inline constexpr concepts::PieTensorLikeRef auto &i_subtract_m(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs, concepts::PieMask auto &&mask);

    inline constexpr concepts::PieTensorLikeRef auto &i_multiply(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs);
    inline constexpr concepts::PieTensorLikeRef auto &i_multiply_m(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs, concepts::PieMask auto &&mask);

    inline constexpr concepts::PieTensorLikeRef auto &i_divide(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs);
    inline constexpr concepts::PieTensorLikeRef auto &i_divide_m(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs, concepts::PieMask auto &&mask);

    inline constexpr concepts::PieTensorLikeRef auto &i_mod(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs);
    inline constexpr concepts::PieTensorLikeRef auto &i_mod_m(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs, concepts::PieMask auto &&mask);

    inline constexpr concepts::PieTensorLikeRef auto &i_negative(concepts::PieTensorLikeRef auto &&arg);
    inline constexpr concepts::PieTensorLikeRef auto &i_negative_m(concepts::PieTensorLikeRef auto &&arg, concepts::PieMask auto &&mask);

    // TODO
    _NODISCARD inline constexpr concepts::PieExp auto x_hypot(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs);
    _NODISCARD inline constexpr concepts::PieExp auto x_deg2rad(concepts::PieTensorLikeRef auto &&arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_rad2deg(concepts::PieTensorLikeRef auto &&arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_round(concepts::PieTensorLikeRef auto &&arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_floor(concepts::PieTensorLikeRef auto &&arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_ceil(concepts::PieTensorLikeRef auto &&arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_trunc(concepts::PieTensorLikeRef auto &&arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_exp(concepts::PieTensorLikeRef auto &&arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_expm1(concepts::PieTensorLikeRef auto &&arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_exp2(concepts::PieTensorLikeRef auto &&arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_log(concepts::PieTensorLikeRef auto &&arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_log10(concepts::PieTensorLikeRef auto &&arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_log2(concepts::PieTensorLikeRef auto &&arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_log1p(concepts::PieTensorLikeRef auto &&arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_copysign(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs);
    _NODISCARD inline constexpr concepts::PieExp auto x_lcm(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs);
    _NODISCARD inline constexpr concepts::PieExp auto x_gcd(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs);
    _NODISCARD inline constexpr concepts::PieExp auto x_reciprocal(concepts::PieTensorLikeRef auto &&arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_power(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs);
    _NODISCARD inline constexpr auto x_modf(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs); // return tuple;
    _NODISCARD inline constexpr concepts::PieExp auto x_angle(concepts::PieTensorLikeRef auto &&arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_real(concepts::PieTensorLikeRef auto &&arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_imag(concepts::PieTensorLikeRef auto &&arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_conj(concepts::PieTensorLikeRef auto &&arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_sqrt(concepts::PieTensorLikeRef auto &&arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_cbrt(concepts::PieTensorLikeRef auto &&arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_square(concepts::PieTensorLikeRef auto &&arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_absolute(concepts::PieTensorLikeRef auto &&arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_sign(concepts::PieTensorLikeRef auto &&arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_heaviside(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs);

#pragma endregion

    namespace operators::pipes
    {
        CPIE_MPL_PIPES_BINARY_DEC(x_add)
        CPIE_MPL_PIPES_BINARY_DEC(x_subtract)
        CPIE_MPL_PIPES_BINARY_DEC(x_multiply)
        CPIE_MPL_PIPES_BINARY_DEC(x_divide)
        CPIE_MPL_PIPES_BINARY_DEC(x_mod)
        CPIE_MPL_PIPES_DEC(x_negative)

        CPIE_MPL_PIPES_BINARY_DEC_INPLACE(i_add)
        CPIE_MPL_PIPES_BINARY_DEC_INPLACE(i_subtract)
        CPIE_MPL_PIPES_BINARY_DEC_INPLACE(i_multiply)
        CPIE_MPL_PIPES_BINARY_DEC_INPLACE(i_divide)
        CPIE_MPL_PIPES_BINARY_DEC_INPLACE(i_mod)
        CPIE_MPL_PIPES_DEC_INPLACE(i_negative)

        CPIE_MPL_PIPES_BINARY_DEC_INPLACE_MASK(i_add_m)
        CPIE_MPL_PIPES_BINARY_DEC_INPLACE_MASK(i_subtract_m)
        CPIE_MPL_PIPES_BINARY_DEC_INPLACE_MASK(i_multiply_m)
        CPIE_MPL_PIPES_BINARY_DEC_INPLACE_MASK(i_divide_m)
        CPIE_MPL_PIPES_BINARY_DEC_INPLACE_MASK(i_mod_m)
        CPIE_MPL_PIPES_DEC_INPLACE_MASK(i_negative_m)
    } // namespace operators::pipes

} // namespace cpie::mpl::math

#endif