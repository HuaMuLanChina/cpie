#ifndef CPIE_MPL_OPERATION_MATH_HYPERBOLIC_HXX
#define CPIE_MPL_OPERATION_MATH_HYPERBOLIC_HXX

#include "mpl/common_defines.hxx"
#include "mpl/virtual_primary_template.hxx"
#include "mpl/concepts.hxx"
#include "mpl/operation/EXP_FUNCTION.HXX"

// refer to https://en.cppreference.com/w/cpp/header/cmath
namespace cpie::mpl
{
    CPIE_EXP_FUNCTION_DEC_UNARY(sinh)
    CPIE_EXP_FUNCTION_DEC_UNARY(cosh)
    CPIE_EXP_FUNCTION_DEC_UNARY(tanh)
    CPIE_EXP_FUNCTION_DEC_UNARY(asinh)
    CPIE_EXP_FUNCTION_DEC_UNARY(acosh)
    CPIE_EXP_FUNCTION_DEC_UNARY(atanh)
}

#endif