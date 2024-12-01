#include <functional>
#include <bit>
#include "mpl/virtual_primary_template.hpp"
#include "mpl/functional.hpp"
#include "mpl/algorithm/element_wise.hpp"
#include "mpl/algorithm/broadcasting.hpp"

namespace cpie
{
    CPIE_EXP_FUNCTION_DEF_UNARY_F(bitwise_not, std::bit_not<void>{})
    CPIE_EXP_FUNCTION_DEF_BINARY_F(bitwise_and, std::bit_and<void>{})
    CPIE_EXP_FUNCTION_DEF_BINARY_F(bitwise_or, std::bit_or<void>{})
    CPIE_EXP_FUNCTION_DEF_BINARY_F(bitwise_xor, std::bit_xor<void>{})
    CPIE_EXP_FUNCTION_DEF_BINARY_F(bitwise_left_shift, functional::binary::bitwise_left_shift<void>{})
    CPIE_EXP_FUNCTION_DEF_BINARY_F(bitwise_right_shift, functional::binary::bitwise_right_shift<void>{})
    CPIE_EXP_FUNCTION_DEF_UNARY_F(bitwise_count, std::popcount<std::remove_reference_t<decltype(arg)>>)
} // namespace cpie