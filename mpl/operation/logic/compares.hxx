#ifndef CPIE_MPL_OPERATION_LOGIC_COMPARES_HXX
#define CPIE_MPL_OPERATION_LOGIC_COMPARES_HXX
namespace cpie::mpl
{
    _NODISCARD inline constexpr concepts::PieBoolExp auto x_equal(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieBoolExp auto x_not_equal(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieBoolExp auto x_greater(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieBoolExp auto x_greater_equal(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieBoolExp auto x_less(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieBoolExp auto x_less_equal(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
} // namespace cpie::mpl
#endif