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
    inline constexpr concepts::PieTensorLikeRef auto &i_add(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs, concepts::PieMask auto &&mask);

    inline constexpr concepts::PieTensorLikeRef auto &i_subtract(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs);
    inline constexpr concepts::PieTensorLikeRef auto &i_subtract(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs, concepts::PieMask auto &&mask);

    inline constexpr concepts::PieTensorLikeRef auto &i_multiply(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs);
    inline constexpr concepts::PieTensorLikeRef auto &i_multiply(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs, concepts::PieMask auto &&mask);

    inline constexpr concepts::PieTensorLikeRef auto &i_divide(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs);
    inline constexpr concepts::PieTensorLikeRef auto &i_divide(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs, concepts::PieMask auto &&mask);

    inline constexpr concepts::PieTensorLikeRef auto &i_mod(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs);
    inline constexpr concepts::PieTensorLikeRef auto &i_mod(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs, concepts::PieMask auto &&mask);

    inline constexpr concepts::PieTensorLikeRef auto &i_negative(concepts::PieTensorLikeRef auto &&arg);
    inline constexpr concepts::PieTensorLikeRef auto &i_negative(concepts::PieTensorLikeRef auto &&arg, concepts::PieMask auto &&mask);

    // TODO
    _NODISCARD inline constexpr concepts::PieExp auto x_hypot(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs);
    _NODISCARD inline constexpr concepts::PieExp auto x_deg2rad(const concepts::PieTensorLikeRef auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_rad2deg(const concepts::PieTensorLikeRef auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_round(const concepts::PieTensorLikeRef auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_floor(const concepts::PieTensorLikeRef auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_ceil(const concepts::PieTensorLikeRef auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_trunc(const concepts::PieTensorLikeRef auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_exp(const concepts::PieTensorLikeRef auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_expm1(const concepts::PieTensorLikeRef auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_exp2(const concepts::PieTensorLikeRef auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_log(const concepts::PieTensorLikeRef auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_log10(const concepts::PieTensorLikeRef auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_log2(const concepts::PieTensorLikeRef auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_log1p(const concepts::PieTensorLikeRef auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_copysign(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs);
    _NODISCARD inline constexpr concepts::PieExp auto x_lcm(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs);
    _NODISCARD inline constexpr concepts::PieExp auto x_gcd(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs);
    _NODISCARD inline constexpr concepts::PieExp auto x_reciprocal(const concepts::PieTensorLikeRef auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_power(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs);
    _NODISCARD inline constexpr auto x_modf(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs); // return tuple;
    _NODISCARD inline constexpr concepts::PieExp auto x_angle(const concepts::PieTensorLikeRef auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_real(const concepts::PieTensorLikeRef auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_imag(const concepts::PieTensorLikeRef auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_conj(const concepts::PieTensorLikeRef auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_sqrt(const concepts::PieTensorLikeRef auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_cbrt(const concepts::PieTensorLikeRef auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_square(const concepts::PieTensorLikeRef auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_absolute(const concepts::PieTensorLikeRef auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_sign(const concepts::PieTensorLikeRef auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_heaviside(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs);

#pragma endregion

} // namespace cpie::mpl::math

#endif