#ifndef CPIE_MPL_OPERATION_LOGIC_BOOLS_HXX
#define CPIE_MPL_OPERATION_LOGIC_BOOLS_HXX

// #include "mpl/concepts.hxx"

namespace cpie::mpl
{
    _NODISCARD inline constexpr concepts::PieBoolExp auto x_logical_not(const concepts::PieBoolTestalbe auto &arg);
    _NODISCARD inline constexpr concepts::PieBoolExp auto x_logical_and(const concepts::PieBoolTestalbe auto &lhs, const concepts::PieBoolTestalbe auto &rhs);
    _NODISCARD inline constexpr concepts::PieBoolExp auto x_logical_or(const concepts::PieBoolTestalbe auto &lhs, const concepts::PieBoolTestalbe auto &rhs);
    _NODISCARD inline constexpr concepts::PieBoolExp auto x_logical_xor(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);

    inline constexpr concepts::PieBoolExp auto &i_logical_not(concepts::PieBoolTestalbe auto &arg);
    inline constexpr concepts::PieBoolExp auto &i_logical_not(concepts::PieBoolTestalbe auto &arg, const concepts::PieMask auto &mask);

    template <typename T = double, T rtol = 1e-05, T atol = 1e-08, bool equal_nan = false>
    struct isclose_config;

    template <typename Tconfig>
    _NODISCARD inline constexpr concepts::PieBoolExp auto x_isclose(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);

    // TODO
    _NODISCARD inline constexpr concepts::PieBoolExp auto x_signbit(const concepts::PieTensorLike auto &arg);

} // namespace cpie::mpl

#endif
