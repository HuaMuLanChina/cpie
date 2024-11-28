#ifndef CPIE_MPL_OPERATION_MATH_HYPERBOLIC_HXX
#define CPIE_MPL_OPERATION_MATH_HYPERBOLIC_HXX

#include "mpl/common_defines.hxx"
#include "mpl/virtual_primary_template.hxx"
#include "mpl/concepts.hxx"
#include "mpl/OPERATOR_PIPES.HXX"

//refer to https://en.cppreference.com/w/cpp/header/cmath
namespace cpie::mpl
{
    _NODISCARD inline constexpr concepts::PieExp auto x_sinh(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_cosh(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_tanh(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_arcsinh(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_asinh(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_arccosh(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_acosh(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_arctanh(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_atanh(const concepts::PieTensorLike auto &arg);

    inline constexpr concepts::PieTensorLike auto &i_sinh(const concepts::PieTensorLike auto &arg);
    inline constexpr concepts::PieTensorLike auto &i_cosh(const concepts::PieTensorLike auto &arg);
    inline constexpr concepts::PieTensorLike auto &i_tanh(const concepts::PieTensorLike auto &arg);
    inline constexpr concepts::PieTensorLike auto &i_arcsinh(const concepts::PieTensorLike auto &arg);
    inline constexpr concepts::PieTensorLike auto &i_asinh(const concepts::PieTensorLike auto &arg);
    inline constexpr concepts::PieTensorLike auto &i_arccosh(const concepts::PieTensorLike auto &arg);
    inline constexpr concepts::PieTensorLike auto &i_acosh(const concepts::PieTensorLike auto &arg);
    inline constexpr concepts::PieTensorLike auto &i_arctanh(const concepts::PieTensorLike auto &arg);
    inline constexpr concepts::PieTensorLike auto &i_atanh(const concepts::PieTensorLike auto &arg);

    inline constexpr concepts::PieTensorLike auto &i_sinh(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask);
    inline constexpr concepts::PieTensorLike auto &i_cosh(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask);
    inline constexpr concepts::PieTensorLike auto &i_tanh(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask);
    inline constexpr concepts::PieTensorLike auto &i_arcsinh(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask);
    inline constexpr concepts::PieTensorLike auto &i_asinh(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask);
    inline constexpr concepts::PieTensorLike auto &i_arccosh(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask);
    inline constexpr concepts::PieTensorLike auto &i_acosh(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask);
    inline constexpr concepts::PieTensorLike auto &i_arctanh(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask);
    inline constexpr concepts::PieTensorLike auto &i_atanh(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask);

}

#endif