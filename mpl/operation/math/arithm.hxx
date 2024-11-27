#ifndef CPIE_MPL_OPERATION_MATH_ARITHM_HXX
#define CPIE_MPL_OPERATION_MATH_ARITHM_HXX

#include "mpl/common_defines.hxx"
#include "mpl/virtual_primary_template.hxx"
#include "mpl/concepts.hxx"
#include "mpl/OPERATOR_PIPES.HXX"

namespace cpie::mpl
{
#pragma region Arithmetic
    _NODISCARD inline constexpr concepts::PieExp auto x_add(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieExp auto x_subtract(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieExp auto x_multiply(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieExp auto x_divide(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieExp auto x_mod(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieExp auto x_negative(const concepts::PieTensorLike auto &arg);

    // inplace op
    inline constexpr concepts::PieTensorLike auto &i_add(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    inline constexpr concepts::PieTensorLike auto &i_add(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs, const concepts::PieMask auto &mask);

    inline constexpr concepts::PieTensorLike auto &i_subtract(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    inline constexpr concepts::PieTensorLike auto &i_subtract(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs, const concepts::PieMask auto &mask);

    inline constexpr concepts::PieTensorLike auto &i_multiply(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    inline constexpr concepts::PieTensorLike auto &i_multiply(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs, const concepts::PieMask auto &mask);

    inline constexpr concepts::PieTensorLike auto &i_divide(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    inline constexpr concepts::PieTensorLike auto &i_divide(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs, const concepts::PieMask auto &mask);

    inline constexpr concepts::PieTensorLike auto &i_mod(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    inline constexpr concepts::PieTensorLike auto &i_mod(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs, const concepts::PieMask auto &mask);

    inline constexpr concepts::PieTensorLike auto &i_negative(concepts::PieTensorLike auto &arg);
    inline constexpr concepts::PieTensorLike auto &i_negative(concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask);

    // TODO
    _NODISCARD inline constexpr concepts::PieExp auto x_hypot(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieExp auto x_deg2rad(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_rad2deg(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_round(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_floor(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_ceil(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_trunc(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_exp(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_expm1(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_exp2(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_log(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_log10(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_log2(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_log1p(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_copysign(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieExp auto x_lcm(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieExp auto x_gcd(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieExp auto x_reciprocal(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_power(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr auto x_modf(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs); // return tuple;
    _NODISCARD inline constexpr concepts::PieExp auto x_angle(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_real(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_imag(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_conj(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_sqrt(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_cbrt(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_square(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_absolute(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_sign(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_heaviside(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);

#pragma endregion

} // namespace cpie::mpl::math

#endif