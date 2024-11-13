#include <functional>
#include "mpl/virtual_primary_template.hpp"
#include "mpl/functional.hpp"
#include "mpl/algorithm/element_wise.hpp"
#include "mpl/algorithm/broadcasting.hpp"

namespace cpie::mpl
{
    inline constexpr concepts::PieExp auto x_bitwise_not(const concepts::PieTensorLike auto &arg)
    {
        return x_unary(arg, std::bit_not<void>{});
    }

    inline constexpr concepts::PieExp auto x_bitwise_and(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        return x_binary(lhs, rhs, std::bit_and<void>{});
    }

    inline constexpr concepts::PieExp auto x_bitwise_or(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        return x_binary(lhs, rhs, std::bit_or<void>{});
    }

    inline constexpr concepts::PieExp auto x_bitwise_xor(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        return x_binary(lhs, rhs, std::bit_xor<void>{});
    }

    inline constexpr concepts::PieExp auto x_bitwise_left_shift(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        return x_binary(lhs, rhs, functional::binary::bitwise_left_shift<void>{});
    }

    inline constexpr concepts::PieExp auto x_bitwise_right_shift(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        return x_binary(lhs, rhs, functional::binary::bitwise_right_shift<void>{});
    }

    inline constexpr concepts::PieTensorLike auto &i_bitwise_not(concepts::PieTensorLike auto &arg)
    {
        alg::inplace_element_wise_op(arg, std::bit_not<void>{});
        return arg;
    }

    inline constexpr concepts::PieTensorLike auto &i_bitwise_not(concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask)
    {
        alg::inplace_element_wise_mop(arg, mask, std::bit_not<void>{});
        return arg;
    }

    inline constexpr concepts::PieTensorLike auto &i_bitwise_and(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        alg::inplace_shape_broadcasting_op(lhs, rhs, std::bit_and<void>{});
        return lhs;
    }

    inline constexpr concepts::PieTensorLike auto &i_bitwise_and(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs, const concepts::PieMask auto &mask)
    {
        alg::inplace_shape_broadcasting_mop(lhs, rhs, mask, std::bit_and<void>{});
        return lhs;
    }

    inline constexpr concepts::PieTensorLike auto &i_bitwise_or(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        alg::inplace_shape_broadcasting_op(lhs, rhs, std::bit_or<void>{});
        return lhs;
    }

    inline constexpr concepts::PieTensorLike auto &i_bitwise_or(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs, const concepts::PieMask auto &mask)
    {
        alg::inplace_shape_broadcasting_mop(lhs, rhs, mask, std::bit_or<void>{});
        return lhs;
    }

    inline constexpr concepts::PieTensorLike auto &i_bitwise_xor(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        alg::inplace_shape_broadcasting_op(lhs, rhs, std::bit_xor<void>{});
        return lhs;
    }

    inline constexpr concepts::PieTensorLike auto &i_bitwise_xor(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs, const concepts::PieMask auto &mask)
    {
        alg::inplace_shape_broadcasting_mop(lhs, rhs, mask, std::bit_xor<void>{});
        return lhs;
    }

    inline constexpr concepts::PieTensorLike auto &i_bitwise_left_shift(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        alg::inplace_shape_broadcasting_op(lhs, rhs, functional::binary::bitwise_left_shift<void>{});
        return lhs;
    }

    inline constexpr concepts::PieTensorLike auto &i_bitwise_left_shift(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs, const concepts::PieMask auto &mask)
    {
        alg::inplace_shape_broadcasting_mop(lhs, rhs, mask, functional::binary::bitwise_left_shift<void>{});
        return lhs;
    }

    inline constexpr concepts::PieTensorLike auto &i_bitwise_right_shift(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        alg::inplace_shape_broadcasting_op(lhs, rhs, functional::binary::bitwise_right_shift<void>{});
        return lhs;
    }

    inline constexpr concepts::PieTensorLike auto &i_bitwise_right_shift(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs, const concepts::PieMask auto &mask)
    {
        alg::inplace_shape_broadcasting_mop(lhs, rhs, mask, functional::binary::bitwise_right_shift<void>{});
        return lhs;
    }

} // namespace cpie::mpl