#include "mpl/tensor.hpp"

namespace cpie::mpl::operators
{
    constexpr concepts::PieExp auto operator+(const concepts::PieTensorLike auto &l, const concepts::PieTensorLike auto &r)
    {
        return x_binary<std::plus>(l, r);
    };

    constexpr concepts::PieExp auto operator-(const concepts::PieTensorLike auto &l, const concepts::PieTensorLike auto &r)
    {
        return x_binary<std::minus>(l, r);
    };

    constexpr concepts::PieExp auto operator*(const concepts::PieTensorLike auto &l, const concepts::PieTensorLike auto &r)
    {
        return x_binary<std::multiplies>(l, r);
    };

    constexpr concepts::PieExp auto operator/(const concepts::PieTensorLike auto &l, const concepts::PieTensorLike auto &r)
    {
        return x_binary<std::divides>(l, r);
    };

    constexpr concepts::PieExp auto operator%(const concepts::PieTensorLike auto &l, const concepts::PieTensorLike auto &r)
    {
        return x_binary<std::modulus>(l, r);
    };

    constexpr concepts::PieExp auto operator-(const concepts::PieTensorLike auto& v)
    {
        return x_unary<std::negate>(v);
    };

} // namespace cpie::mpl::operator