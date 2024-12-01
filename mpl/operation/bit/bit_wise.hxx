#ifndef CPIE_MPL_OPERATION_BIT_BIT_WISE_HXX
#define CPIE_MPL_OPERATION_BIT_BIT_WISE_HXX

#include "mpl/common_defines.hxx"
#include "mpl/virtual_primary_template.hxx"

namespace cpie
{
    CPIE_EXP_FUNCTION_DEC_UNARY(bitwise_not)
    CPIE_EXP_FUNCTION_DEC_BINARY(bitwise_and)
    CPIE_EXP_FUNCTION_DEC_BINARY(bitwise_or)
    CPIE_EXP_FUNCTION_DEC_BINARY(bitwise_xor)
    CPIE_EXP_FUNCTION_DEC_BINARY(bitwise_left_shift)
    CPIE_EXP_FUNCTION_DEC_BINARY(bitwise_right_shift)
    CPIE_EXP_FUNCTION_DEC_UNARY(bitwise_count)
} // namespace cpie

#endif