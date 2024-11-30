#ifndef CPIE_MPL_OPERATION_MATH_TRIGONOMETRIC_HXX
#define CPIE_MPL_OPERATION_MATH_TRIGONOMETRIC_HXX

#include "mpl/common_defines.hxx"
#include "mpl/virtual_primary_template.hxx"
#include "mpl/concepts.hxx"
#include "mpl/operation/EXP_FUNCTION.HXX"
#include "mpl/OPERATOR_PIPES.HXX"

// refer to https://en.cppreference.com/w/cpp/header/cmath
namespace cpie::mpl
{
    CPIE_EXP_FUNCTION_DEC_UNARY(sin)
    CPIE_EXP_FUNCTION_DEC_UNARY(cos)
    CPIE_EXP_FUNCTION_DEC_UNARY(tan)
    CPIE_EXP_FUNCTION_DEC_UNARY(asin)
    CPIE_EXP_FUNCTION_DEC_UNARY(acos)
    CPIE_EXP_FUNCTION_DEC_UNARY(atan)
    CPIE_EXP_FUNCTION_DEC_UNARY(sinc)
    
    CPIE_EXP_FUNCTION_DEC_BINARY(atan2)
}

#endif