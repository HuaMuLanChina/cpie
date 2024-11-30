#ifndef CPIE_MPL_OPERATION_LOGIC_COMPARES_HXX
#define CPIE_MPL_OPERATION_LOGIC_COMPARES_HXX

#include "mpl/concepts.hxx"
#include "mpl/operation/EXP_FUNCTION.HXX"

namespace cpie
{
    _NODISCARD inline constexpr concepts::PieBoolExp auto x_equal(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs);
    _NODISCARD inline constexpr concepts::PieBoolExp auto x_not_equal(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs);
    _NODISCARD inline constexpr concepts::PieBoolExp auto x_greater(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs);
    _NODISCARD inline constexpr concepts::PieBoolExp auto x_greater_equal(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs);
    _NODISCARD inline constexpr concepts::PieBoolExp auto x_less(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs);
    _NODISCARD inline constexpr concepts::PieBoolExp auto x_less_equal(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs);

    CPIE_MPL_PIPES_BINARY_DEC(x_equal)
    CPIE_MPL_PIPES_BINARY_DEC(x_not_equal)
    CPIE_MPL_PIPES_BINARY_DEC(x_greater)
    CPIE_MPL_PIPES_BINARY_DEC(x_greater_equal)
    CPIE_MPL_PIPES_BINARY_DEC(x_less)
    CPIE_MPL_PIPES_BINARY_DEC(x_less_equal)

    CPIE_EXP_FUNCTION_DEC_BINARY(isgreater)
    CPIE_EXP_FUNCTION_DEC_BINARY(isgreaterequal)
    CPIE_EXP_FUNCTION_DEC_BINARY(isless)
    CPIE_EXP_FUNCTION_DEC_BINARY(islessequal)
    CPIE_EXP_FUNCTION_DEC_BINARY(islessgreater)
} // namespace cpie
#endif