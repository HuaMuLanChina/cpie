#include "mpl/virtual_primary_template.hpp"

namespace cpie::mpl
{
    inline constexpr concepts::PieExp auto x_add(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        return x_binary<std::plus>(lhs, rhs);
    };

    inline constexpr concepts::PieExp auto x_subtract(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        return x_binary<std::minus>(lhs, rhs);
    };

    inline constexpr concepts::PieExp auto x_multiply(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        return x_binary<std::multiplies>(lhs, rhs);
    };

    inline constexpr concepts::PieExp auto x_divide(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        return x_binary<std::divides>(lhs, rhs);
    };

    inline constexpr concepts::PieExp auto x_mod(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        return x_binary<std::modulus>(lhs, rhs);
    };

    inline constexpr concepts::PieExp auto x_negative(const concepts::PieTensorLike auto &arg)
    {
        return x_unary<std::negate>(arg);
    };

}