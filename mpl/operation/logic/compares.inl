#include "mpl/functional/binary/functional_op.hpp"
namespace cpie
{
    inline constexpr concepts::PieBoolExp auto x_equal(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {
        return x_binary<functional::binary::equal_to>(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
    }

    inline constexpr concepts::PieBoolExp auto x_not_equal(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {
        return x_binary<functional::binary::not_equal_to>(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
    }

    inline constexpr concepts::PieBoolExp auto x_greater(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {
        return x_binary<functional::binary::greater>(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
    }

    inline constexpr concepts::PieBoolExp auto x_greater_equal(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {
        return x_binary<functional::binary::greater_equal>(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
    }

    inline constexpr concepts::PieBoolExp auto x_less(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {
        return x_binary<functional::binary::less>(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
    }

    inline constexpr concepts::PieBoolExp auto x_less_equal(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {
        return x_binary<functional::binary::less_equal>(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
    }

    CPIE_MPL_PIPES_BINARY_DEF(x_equal)
    CPIE_MPL_PIPES_BINARY_DEF(x_not_equal)
    CPIE_MPL_PIPES_BINARY_DEF(x_greater)
    CPIE_MPL_PIPES_BINARY_DEF(x_greater_equal)
    CPIE_MPL_PIPES_BINARY_DEF(x_less)
    CPIE_MPL_PIPES_BINARY_DEF(x_less_equal)

    CPIE_EXP_FUNCTION_DEF_BINARY_T(isgreater, functional::binary::isgreater)
    CPIE_EXP_FUNCTION_DEF_BINARY_T(isgreaterequal, functional::binary::isgreaterequal)
    CPIE_EXP_FUNCTION_DEF_BINARY_T(isless, functional::binary::isless)
    CPIE_EXP_FUNCTION_DEF_BINARY_T(islessequal, functional::binary::islessequal)
    CPIE_EXP_FUNCTION_DEF_BINARY_T(islessgreater, functional::binary::islessgreater)
} // namespace cpie