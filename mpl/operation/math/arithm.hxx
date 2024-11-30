#ifndef CPIE_MPL_OPERATION_MATH_ARITHM_HXX
#define CPIE_MPL_OPERATION_MATH_ARITHM_HXX

#include "mpl/common_defines.hxx"
#include "mpl/virtual_primary_template.hxx"
#include "mpl/concepts.hxx"
#include "mpl/operation/EXP_FUNCTION.HXX"

namespace cpie::mpl
{
#pragma region Arithmetic
    CPIE_EXP_FUNCTION_DEC_BINARY(add)
    CPIE_EXP_FUNCTION_DEC_BINARY(subtract)
    CPIE_EXP_FUNCTION_DEC_BINARY(multiply)
    CPIE_EXP_FUNCTION_DEC_BINARY(divide)
    CPIE_EXP_FUNCTION_DEC_BINARY(mod)

    CPIE_EXP_FUNCTION_DEC_UNARY(negative)
#pragma endregion

#pragma region Basic operations
    CPIE_EXP_FUNCTION_DEC_UNARY(fabs)
    CPIE_EXP_FUNCTION_DEC_BINARY(fmod)
    CPIE_EXP_FUNCTION_DEC_BINARY(remainder)
    CPIE_EXP_FUNCTION_DEC_BINARY(remquo)
    // no triple for fma 3 inputs  fused multiply-add operation
    CPIE_EXP_FUNCTION_DEC_BINARY(fmax)
    CPIE_EXP_FUNCTION_DEC_BINARY(fmin)
    CPIE_EXP_FUNCTION_DEC_BINARY(fdim)
    // no test on strings for nan
#pragma endregion
// Linear interpolation
//  no triple for lerp 3 inputs  fused multiply-add operation
#pragma region Exponential functions
    CPIE_EXP_FUNCTION_DEC_UNARY(exp)
    CPIE_EXP_FUNCTION_DEC_UNARY(exp2)
    CPIE_EXP_FUNCTION_DEC_UNARY(expm1)
    CPIE_EXP_FUNCTION_DEC_UNARY(log)
    CPIE_EXP_FUNCTION_DEC_UNARY(log10)
    CPIE_EXP_FUNCTION_DEC_UNARY(log2)
    CPIE_EXP_FUNCTION_DEC_UNARY(log1p)
#pragma endregion

#pragma region Exponential functions
    CPIE_EXP_FUNCTION_DEC_BINARY(pow)
    CPIE_EXP_FUNCTION_DEC_UNARY(sqrt)
    CPIE_EXP_FUNCTION_DEC_UNARY(cbrt)
    CPIE_EXP_FUNCTION_DEC_UNARY(hypot)
#pragma endregion

#pragma region Error and gamma functions
    CPIE_EXP_FUNCTION_DEC_UNARY(erf)
    CPIE_EXP_FUNCTION_DEC_UNARY(erfc)
    CPIE_EXP_FUNCTION_DEC_UNARY(tgamma)
    CPIE_EXP_FUNCTION_DEC_UNARY(lgamma)
#pragma endregion

#pragma region Nearest integer floating-point operations
    CPIE_EXP_FUNCTION_DEC_UNARY(ceil)
    CPIE_EXP_FUNCTION_DEC_UNARY(floor)
    CPIE_EXP_FUNCTION_DEC_UNARY(trunc)
    CPIE_EXP_FUNCTION_DEC_UNARY(round)
    CPIE_EXP_FUNCTION_DEC_UNARY(lround)
    CPIE_EXP_FUNCTION_DEC_UNARY(llround)
    CPIE_EXP_FUNCTION_DEC_UNARY(nearbyint)
    CPIE_EXP_FUNCTION_DEC_UNARY(rint)
    CPIE_EXP_FUNCTION_DEC_UNARY(lrint)
    CPIE_EXP_FUNCTION_DEC_UNARY(llrint)
#pragma endregion

#pragma region Floating-point manipulation functions
    // later for frexp
    CPIE_EXP_FUNCTION_DEC_BINARY(ldexp)
    // later for modf
    //_NODISCARD inline constexpr auto x_modf(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs); // return tuple;
    CPIE_EXP_FUNCTION_DEC_BINARY(scalbn)
    CPIE_EXP_FUNCTION_DEC_BINARY(scalbln)
    CPIE_EXP_FUNCTION_DEC_UNARY(ilogb)
    CPIE_EXP_FUNCTION_DEC_UNARY(logb)
    CPIE_EXP_FUNCTION_DEC_BINARY(nextafter)
    CPIE_EXP_FUNCTION_DEC_BINARY(nexttoward)
    CPIE_EXP_FUNCTION_DEC_BINARY(copysign)
#pragma endregion

#pragma region Classification and comparison
    CPIE_EXP_FUNCTION_DEC_UNARY(fpclassify)
    CPIE_EXP_FUNCTION_DEC_UNARY(isfinite)
    CPIE_EXP_FUNCTION_DEC_UNARY(isinf)
    CPIE_EXP_FUNCTION_DEC_UNARY(isnan)
    CPIE_EXP_FUNCTION_DEC_UNARY(isnormal)
    CPIE_EXP_FUNCTION_DEC_UNARY(signbit)
    CPIE_EXP_FUNCTION_DEC_BINARY(isgreater)
    CPIE_EXP_FUNCTION_DEC_BINARY(isgreaterequal)
    CPIE_EXP_FUNCTION_DEC_BINARY(isless)
    CPIE_EXP_FUNCTION_DEC_BINARY(islessequal)
    CPIE_EXP_FUNCTION_DEC_BINARY(islessgreater)
    CPIE_EXP_FUNCTION_DEC_BINARY(isunordered)
#pragma endregion

#pragma region Mathematical special functions
#pragma endregion

#pragma region utls
    CPIE_EXP_FUNCTION_DEC_UNARY(deg2rad)
    CPIE_EXP_FUNCTION_DEC_UNARY(rad2deg)
    CPIE_EXP_FUNCTION_DEC_UNARY(reciprocal)
    CPIE_EXP_FUNCTION_DEC_UNARY(sign)
#pragma endregion

#pragma region complex
    _NODISCARD inline constexpr concepts::PieExp auto x_real(concepts::PieTensorLikeRef auto &&arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_imag(concepts::PieTensorLikeRef auto &&arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_conj(concepts::PieTensorLikeRef auto &&arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_angle(concepts::PieTensorLikeRef auto &&arg);
#pragma endregion

#pragma region numeric
    CPIE_EXP_FUNCTION_DEC_BINARY(lcm)
    CPIE_EXP_FUNCTION_DEC_BINARY(gcd)
#pragma endregion
    // TODO
    _NODISCARD inline constexpr concepts::PieExp auto x_heaviside(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs);

} // namespace cpie::mpl::math

#endif