#include "mpl/algorithm/broadcasting.hpp"
#include "mpl/algorithm/element_wise.hpp"

namespace cpie::mpl
{
#pragma region Arithmetic

    // inplace op
    inline constexpr concepts::PieTensorLike auto &i_add(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        alg::inplace_shape_broadcasting_op<std::plus>(lhs, rhs);
        return lhs;
    }
    _NODISCARD inline constexpr concepts::PieTensorLike auto &i_add(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs, const concepts::PieMask auto &mask)
    {
        alg::inplace_shape_broadcasting_mop<std::plus>(lhs, rhs, mask);
        return lhs;
    }

    _NODISCARD inline constexpr concepts::PieTensorLike auto &i_subtract(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        alg::inplace_shape_broadcasting_op<std::minus>(lhs, rhs);
        return lhs;
    }
    _NODISCARD inline constexpr concepts::PieTensorLike auto &i_subtract(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs, const concepts::PieMask auto &mask)
    {
        alg::inplace_shape_broadcasting_mop<std::minus>(lhs, rhs, mask);
        return lhs;
    }

    _NODISCARD inline constexpr concepts::PieTensorLike auto &i_multiply(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        alg::inplace_shape_broadcasting_op<std::multiplies>(lhs, rhs);
        return lhs;
    }
    _NODISCARD inline constexpr concepts::PieTensorLike auto &i_multiply(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs, const concepts::PieMask auto &mask)
    {
        alg::inplace_shape_broadcasting_mop<std::multiplies>(lhs, rhs, mask);
        return lhs;
    }

    _NODISCARD inline constexpr concepts::PieTensorLike auto &i_divide(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        alg::inplace_shape_broadcasting_op<std::divides>(lhs, rhs);
        return lhs;
    }
    _NODISCARD inline constexpr concepts::PieTensorLike auto &i_divide(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs, const concepts::PieMask auto &mask)
    {
        alg::inplace_shape_broadcasting_mop<std::divides>(lhs, rhs, mask);
        return lhs;
    }

    _NODISCARD inline constexpr concepts::PieTensorLike auto &i_mod(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        alg::inplace_shape_broadcasting_op<std::modulus>(lhs, rhs);
        return lhs;
    }

    _NODISCARD inline constexpr concepts::PieTensorLike auto &i_mod(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs, const concepts::PieMask auto &mask)
    {
        alg::inplace_shape_broadcasting_mop<std::modulus>(lhs, rhs, mask);
        return lhs;
    }

    _NODISCARD inline constexpr concepts::PieTensorLike auto &i_negative(const concepts::PieTensorLike auto &arg)
    {
        alg::inplace_element_wise_op<std::negate>(arg);
        return arg;
    }

    _NODISCARD inline constexpr concepts::PieTensorLike auto &i_negative(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask)
    {
        alg::inplace_element_wise_mop<std::negate>(arg, mask);
        return arg;
    }
#pragma endregion
}