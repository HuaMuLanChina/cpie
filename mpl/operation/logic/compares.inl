#include "mpl/functional/binary/functional_op.hpp"
namespace cpie::mpl
{
    inline constexpr concepts::PieBoolExp auto x_equal(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        return x_binary<functional::binary::equal_to>(lhs, rhs);
    }

    inline constexpr concepts::PieBoolExp auto x_not_equal(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        return x_binary<functional::binary::not_equal_to>(lhs, rhs);
    }

    inline constexpr concepts::PieBoolExp auto x_greater(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        return x_binary<functional::binary::greater>(lhs, rhs);
    }

    inline constexpr concepts::PieBoolExp auto x_greater_equal(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        return x_binary<functional::binary::greater_equal>(lhs, rhs);
    }

    inline constexpr concepts::PieBoolExp auto x_less(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        return x_binary<functional::binary::less>(lhs, rhs);
    }

    inline constexpr concepts::PieBoolExp auto x_less_equal(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        return x_binary<functional::binary::less_equal>(lhs, rhs);
    }
} // namespace cpie::mpl