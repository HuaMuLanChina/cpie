#ifndef CPIE_MPL_OPERATION_BIT_BIT_WISE_HXX
#define CPIE_MPL_OPERATION_BIT_BIT_WISE_HXX

#include "mpl/common_defines.hxx"
#include "mpl/virtual_primary_template.hxx"

namespace cpie::mpl
{
    _NODISCARD inline constexpr concepts::PieExp auto x_bitwise_not(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_bitwise_and(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieExp auto x_bitwise_or(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieExp auto x_bitwise_xor(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieExp auto x_bitwise_left_shift(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieExp auto x_bitwise_right_shift(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);

    inline constexpr concepts::PieTensorLike auto &i_bitwise_not(concepts::PieTensorLike auto &arg);
    inline constexpr concepts::PieTensorLike auto &i_bitwise_not(concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask);

    inline constexpr concepts::PieTensorLike auto &i_bitwise_and(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    inline constexpr concepts::PieTensorLike auto &i_bitwise_and(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs, const concepts::PieMask auto &mask);

    inline constexpr concepts::PieTensorLike auto &i_bitwise_or(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    inline constexpr concepts::PieTensorLike auto &i_bitwise_or(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs, const concepts::PieMask auto &mask);

    inline constexpr concepts::PieTensorLike auto &i_bitwise_xor(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    inline constexpr concepts::PieTensorLike auto &i_bitwise_xor(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs, const concepts::PieMask auto &mask);

    inline constexpr concepts::PieTensorLike auto &i_bitwise_left_shift(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    inline constexpr concepts::PieTensorLike auto &i_bitwise_left_shift(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs, const concepts::PieMask auto &mask);

    inline constexpr concepts::PieTensorLike auto &i_bitwise_right_shift(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    inline constexpr concepts::PieTensorLike auto &i_bitwise_right_shift(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs, const concepts::PieMask auto &mask);

    //-------TODO
    _NODISCARD inline constexpr concepts::PieExp auto x_bitwise_count(const concepts::PieTensorLike auto &arg);
} // namespace cpie::mpl

#endif