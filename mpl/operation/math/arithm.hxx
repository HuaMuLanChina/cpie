#ifndef CPIE_MPL_OPERATION_MATH_ARITHM_HXX
#define CPIE_MPL_OPERATION_MATH_ARITHM_HXX

#include "mpl/common_defines.hxx"
#include "mpl/virtual_primary_template.hxx"
#include "mpl/concepts.hxx"
#include "mpl/OPERATOR_PIPES.HXX"

namespace cpie::mpl
{
#pragma region Arithmetic
    _NODISCARD inline constexpr concepts::PieExp auto x_add(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieExp auto x_subtract(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieExp auto x_multiply(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieExp auto x_divide(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieExp auto x_mod(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieExp auto x_negative(const concepts::PieTensorLike auto &arg);

    // inplace op
    inline constexpr concepts::PieTensorLike auto &i_add(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    inline constexpr concepts::PieTensorLike auto &i_add(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs, const concepts::PieMask auto &mask);

    inline constexpr concepts::PieTensorLike auto &i_subtract(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    inline constexpr concepts::PieTensorLike auto &i_subtract(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs, const concepts::PieMask auto &mask);

    inline constexpr concepts::PieTensorLike auto &i_multiply(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    inline constexpr concepts::PieTensorLike auto &i_multiply(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs, const concepts::PieMask auto &mask);

    inline constexpr concepts::PieTensorLike auto &i_divide(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    inline constexpr concepts::PieTensorLike auto &i_divide(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs, const concepts::PieMask auto &mask);

    inline constexpr concepts::PieTensorLike auto &i_mod(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    inline constexpr concepts::PieTensorLike auto &i_mod(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs, const concepts::PieMask auto &mask);

    inline constexpr concepts::PieTensorLike auto &i_negative(concepts::PieTensorLike auto &arg);
    inline constexpr concepts::PieTensorLike auto &i_negative(concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask);
#pragma endregion

#pragma region pipes
    namespace pipes
    {

    } // namespace pipes
#pragma endregion
} // namespace cpie::mpl::math

#endif