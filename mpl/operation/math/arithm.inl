#include "mpl/virtual_primary_template.hpp"
#include "mpl/algorithm/broadcasting.hpp"
#include "mpl/algorithm/element_wise.hpp"
#include "mpl/functional.hpp"

namespace cpie::mpl
{
#pragma region Arithmetic
    CPIE_EXP_FUNCTION_DEF_BINARY_T(add, std::plus)
    CPIE_EXP_FUNCTION_DEF_BINARY_T(subtract, std::minus)
    CPIE_EXP_FUNCTION_DEF_BINARY_T(multiply, std::multiplies)
    CPIE_EXP_FUNCTION_DEF_BINARY_T(divide, std::divides)
    CPIE_EXP_FUNCTION_DEF_BINARY_T(mod, std::modulus)
    CPIE_EXP_FUNCTION_DEF_UNARY_T(negative, std::negate)
#pragma endregion

#pragma region Basic operations
    CPIE_EXP_FUNCTION_DEF_UNARY(fabs)
    CPIE_EXP_FUNCTION_DEF_BINARY(fmod)
    CPIE_EXP_FUNCTION_DEF_BINARY(remainder)
    CPIE_EXP_FUNCTION_DEF_BINARY(remquo)
    CPIE_EXP_FUNCTION_DEF_BINARY(fmax)
    CPIE_EXP_FUNCTION_DEF_BINARY(fmin)
    CPIE_EXP_FUNCTION_DEF_BINARY(fdim)
#pragma endregion

#pragma region Exponential functions
    CPIE_EXP_FUNCTION_DEF_UNARY(exp)
    CPIE_EXP_FUNCTION_DEF_UNARY(exp2)
    CPIE_EXP_FUNCTION_DEF_UNARY(expm1)
    CPIE_EXP_FUNCTION_DEF_UNARY(log)
    CPIE_EXP_FUNCTION_DEF_UNARY(log10)
    CPIE_EXP_FUNCTION_DEF_UNARY(log2)
    CPIE_EXP_FUNCTION_DEF_UNARY(log1p)
#pragma endregion

#pragma region Exponential functions
    CPIE_EXP_FUNCTION_DEF_BINARY(pow)
    CPIE_EXP_FUNCTION_DEF_UNARY(sqrt)
    CPIE_EXP_FUNCTION_DEF_UNARY(cbrt)
    CPIE_EXP_FUNCTION_DEF_UNARY(hypot)
#pragma endregion

#pragma region Error and gamma functions
    CPIE_EXP_FUNCTION_DEF_UNARY(erf)
    CPIE_EXP_FUNCTION_DEF_UNARY(erfc)
    CPIE_EXP_FUNCTION_DEF_UNARY(tgamma)
    CPIE_EXP_FUNCTION_DEF_UNARY(lgamma)
#pragma endregion

#pragma region Nearest integer floating-point operations
    CPIE_EXP_FUNCTION_DEF_UNARY(ceil)
    CPIE_EXP_FUNCTION_DEF_UNARY(floor)
    CPIE_EXP_FUNCTION_DEF_UNARY(trunc)
    CPIE_EXP_FUNCTION_DEF_UNARY(round)
    CPIE_EXP_FUNCTION_DEF_UNARY(lround)
    CPIE_EXP_FUNCTION_DEF_UNARY(llround)
    CPIE_EXP_FUNCTION_DEF_UNARY(nearbyint)
    CPIE_EXP_FUNCTION_DEF_UNARY(rint)
    CPIE_EXP_FUNCTION_DEF_UNARY(lrint)
    CPIE_EXP_FUNCTION_DEF_UNARY(llrint)
#pragma endregion

#pragma region Floating-point manipulation functions
    CPIE_EXP_FUNCTION_DEF_BINARY(ldexp)
    CPIE_EXP_FUNCTION_DEF_BINARY(scalbn)
    CPIE_EXP_FUNCTION_DEF_BINARY(scalbln)
    CPIE_EXP_FUNCTION_DEF_UNARY(ilogb)
    CPIE_EXP_FUNCTION_DEF_UNARY(logb)
    CPIE_EXP_FUNCTION_DEF_BINARY(nextafter)
    CPIE_EXP_FUNCTION_DEF_BINARY(nexttoward)
    CPIE_EXP_FUNCTION_DEF_BINARY(copysign)
#pragma endregion

#pragma region Classification and comparison
    CPIE_EXP_FUNCTION_DEF_UNARY_T(fpclassify, functional::unary::fpclassify)
    CPIE_EXP_FUNCTION_DEF_UNARY_T(isfinite, functional::unary::isfinite)
    CPIE_EXP_FUNCTION_DEF_UNARY_T(isinf, functional::unary::isinf)
    CPIE_EXP_FUNCTION_DEF_UNARY_T(isnan, functional::unary::isnan)
    CPIE_EXP_FUNCTION_DEF_UNARY_T(isnormal, functional::unary::isnormal)
    CPIE_EXP_FUNCTION_DEF_UNARY_T(signbit, functional::unary::signbit)
    CPIE_EXP_FUNCTION_DEF_BINARY_T(isgreater, functional::binary::isgreater)
    CPIE_EXP_FUNCTION_DEF_BINARY_T(isgreaterequal, functional::binary::isgreaterequal)
    CPIE_EXP_FUNCTION_DEF_BINARY_T(isless, functional::binary::isless)
    CPIE_EXP_FUNCTION_DEF_BINARY_T(islessequal, functional::binary::islessequal)
    CPIE_EXP_FUNCTION_DEF_BINARY_T(islessgreater, functional::binary::islessgreater)
    CPIE_EXP_FUNCTION_DEF_BINARY_T(isunordered, functional::binary::isunordered)
#pragma endregion

#pragma region utls
    CPIE_EXP_FUNCTION_DEF_UNARY_T(deg2rad, functional::unary::deg2rad)
    CPIE_EXP_FUNCTION_DEF_UNARY_T(rad2deg, functional::unary::rad2deg)
    CPIE_EXP_FUNCTION_DEF_UNARY_T(reciprocal, functional::unary::reciprocal)
    CPIE_EXP_FUNCTION_DEF_UNARY_T(sign, functional::unary::sign)
#pragma endregion

#pragma region numeric
#ifdef __cpp_lib_gcd_lcm
    CPIE_EXP_FUNCTION_DEF_BINARY_T(lcm, functional::binary::lcm)
    CPIE_EXP_FUNCTION_DEF_BINARY_T(gcd, functional::binary::gcd)
#endif
#pragma endregion

}