#ifndef CPIE_MPL_OPERATION_BIT_BIT_WISE_HXX
#define CPIE_MPL_OPERATION_BIT_BIT_WISE_HXX

#include "mpl/common_defines.hpp"
#include "mpl/virtual_primary_template.hpp"

namespace cpie::mpl
{
    _NODISCARD inline constexpr concepts::PieExp auto x_bitwise_not(const concepts::PieTensorLike auto &a);
    _NODISCARD inline constexpr concepts::PieExp auto x_bitwise_and(const concepts::PieTensorLike auto &a, const concepts::PieTensorLike auto &b);
    _NODISCARD inline constexpr concepts::PieExp auto x_bitwise_or(const concepts::PieTensorLike auto &a, const concepts::PieTensorLike auto &b);
    _NODISCARD inline constexpr concepts::PieExp auto x_bitwise_xor(const concepts::PieTensorLike auto &a, const concepts::PieTensorLike auto &b);
    _NODISCARD inline constexpr concepts::PieExp auto x_bitwise_left_shift(const concepts::PieTensorLike auto &a, const concepts::PieTensorLike auto &b);
    _NODISCARD inline constexpr concepts::PieExp auto x_bitwise_right_shift(const concepts::PieTensorLike auto &a, const concepts::PieTensorLike auto &b);
    
} // namespace cpie::mpl


#endif