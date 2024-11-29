#include "mpl/virtual_primary_template.hpp"

namespace cpie::mpl
{
    inline constexpr concepts::PieExp auto x_add(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {
        return x_binary<std::plus>(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
    }

    inline constexpr concepts::PieExp auto x_subtract(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {
        return x_binary<std::minus>(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
    }

    inline constexpr concepts::PieExp auto x_multiply(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {
        return x_binary<std::multiplies>(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
    }

    inline constexpr concepts::PieExp auto x_divide(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {
        return x_binary<std::divides>(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
    }

    inline constexpr concepts::PieExp auto x_mod(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {
        return x_binary<std::modulus>(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
    }

    inline constexpr concepts::PieExp auto x_negative(concepts::PieTensorLikeRef auto &&arg)
    {
        return x_unary<std::negate>(static_cast<decltype(arg)>(arg));
    }

}