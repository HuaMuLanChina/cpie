#include <functional>
#include "mpl/functional.hpp"

namespace cpie::mpl
{
    _NODISCARD inline constexpr concepts::PieExp auto x_bitwise_not(const concepts::PieTensorLike auto &a)
    {
        return x_unary(a, std::bit_not<void>{});
    }

    _NODISCARD inline constexpr concepts::PieExp auto x_bitwise_and(const concepts::PieTensorLike auto &a, const concepts::PieTensorLike auto &b)
    {
        return x_binary(a, b, std::bit_and<void>{});
    }

    _NODISCARD inline constexpr concepts::PieExp auto x_bitwise_or(const concepts::PieTensorLike auto &a, const concepts::PieTensorLike auto &b)
    {
        return x_binary(a, b, std::bit_or<void>{});
    }

    _NODISCARD inline constexpr concepts::PieExp auto x_bitwise_xor(const concepts::PieTensorLike auto &a, const concepts::PieTensorLike auto &b)
    {
        return x_binary(a, b, std::bit_xor<void>{});
    }

    _NODISCARD inline constexpr concepts::PieExp auto x_bitwise_left_shift(const concepts::PieTensorLike auto &a, const concepts::PieTensorLike auto &b)
    {
        return x_binary(a, b, functional::binary::bitwise_left_shift<void>{});
    }

    _NODISCARD inline constexpr concepts::PieExp auto x_bitwise_right_shift(const concepts::PieTensorLike auto &a, const concepts::PieTensorLike auto &b)
    {
        return x_binary(a, b, functional::binary::bitwise_right_shift<void>{});
    }

} // namespace cpie::mpl