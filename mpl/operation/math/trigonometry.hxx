#ifndef CPIE_MPL_OPERATION_MATH_TRIGONOMETRY_HXX
#define CPIE_MPL_OPERATION_MATH_TRIGONOMETRY_HXX

#include "mpl/common_defines.hxx"
#include "mpl/virtual_primary_template.hxx"
#include "mpl/concepts.hxx"
#include "mpl/OPERATOR_PIPES.HXX"

namespace cpie::mpl
{
    _NODISCARD inline constexpr concepts::PieExp auto x_sin(const concepts::PieTensorLike auto &arg);
    // _NODISCARD inline constexpr concepts::PieExp auto x_sin(concepts::PieTensorLike auto &&arg) = delete;
    _NODISCARD inline constexpr concepts::PieExp auto x_cos(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_tan(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_arcsin(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_asin(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_arccos(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_acos(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_arctan(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_atan(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_arctan2(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_atan2(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_sinh(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_cosh(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_tanh(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_arcsinh(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_asinh(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_arccosh(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_acosh(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_arctanh(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_atanh(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_sinc(const concepts::PieTensorLike auto &arg);

    inline constexpr concepts::PieTensorLike auto &i_sin(const concepts::PieTensorLike auto &arg);
    inline constexpr concepts::PieTensorLike auto &i_cos(const concepts::PieTensorLike auto &arg);
    inline constexpr concepts::PieTensorLike auto &i_tan(const concepts::PieTensorLike auto &arg);
    inline constexpr concepts::PieTensorLike auto &i_arcsin(const concepts::PieTensorLike auto &arg);
    inline constexpr concepts::PieTensorLike auto &i_asin(const concepts::PieTensorLike auto &arg);
    inline constexpr concepts::PieTensorLike auto &i_arccos(const concepts::PieTensorLike auto &arg);
    inline constexpr concepts::PieTensorLike auto &i_acos(const concepts::PieTensorLike auto &arg);
    inline constexpr concepts::PieTensorLike auto &i_arctan(const concepts::PieTensorLike auto &arg);
    inline constexpr concepts::PieTensorLike auto &i_atan(const concepts::PieTensorLike auto &arg);
    inline constexpr concepts::PieTensorLike auto &i_arctan2(const concepts::PieTensorLike auto &arg);
    inline constexpr concepts::PieTensorLike auto &i_atan2(const concepts::PieTensorLike auto &arg);
    inline constexpr concepts::PieTensorLike auto &i_sinh(const concepts::PieTensorLike auto &arg);
    inline constexpr concepts::PieTensorLike auto &i_cosh(const concepts::PieTensorLike auto &arg);
    inline constexpr concepts::PieTensorLike auto &i_tanh(const concepts::PieTensorLike auto &arg);
    inline constexpr concepts::PieTensorLike auto &i_arcsinh(const concepts::PieTensorLike auto &arg);
    inline constexpr concepts::PieTensorLike auto &i_asinh(const concepts::PieTensorLike auto &arg);
    inline constexpr concepts::PieTensorLike auto &i_arccosh(const concepts::PieTensorLike auto &arg);
    inline constexpr concepts::PieTensorLike auto &i_acosh(const concepts::PieTensorLike auto &arg);
    inline constexpr concepts::PieTensorLike auto &i_arctanh(const concepts::PieTensorLike auto &arg);
    inline constexpr concepts::PieTensorLike auto &i_atanh(const concepts::PieTensorLike auto &arg);
    inline constexpr concepts::PieTensorLike auto &i_sinc(const concepts::PieTensorLike auto &arg);

    inline constexpr concepts::PieTensorLike auto &i_sin(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask);
    inline constexpr concepts::PieTensorLike auto &i_cos(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask);
    inline constexpr concepts::PieTensorLike auto &i_tan(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask);
    inline constexpr concepts::PieTensorLike auto &i_arcsin(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask);
    inline constexpr concepts::PieTensorLike auto &i_asin(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask);
    inline constexpr concepts::PieTensorLike auto &i_arccos(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask);
    inline constexpr concepts::PieTensorLike auto &i_acos(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask);
    inline constexpr concepts::PieTensorLike auto &i_arctan(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask);
    inline constexpr concepts::PieTensorLike auto &i_atan(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask);
    inline constexpr concepts::PieTensorLike auto &i_arctan2(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask);
    inline constexpr concepts::PieTensorLike auto &i_atan2(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask);
    inline constexpr concepts::PieTensorLike auto &i_sinh(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask);
    inline constexpr concepts::PieTensorLike auto &i_cosh(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask);
    inline constexpr concepts::PieTensorLike auto &i_tanh(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask);
    inline constexpr concepts::PieTensorLike auto &i_arcsinh(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask);
    inline constexpr concepts::PieTensorLike auto &i_asinh(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask);
    inline constexpr concepts::PieTensorLike auto &i_arccosh(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask);
    inline constexpr concepts::PieTensorLike auto &i_acosh(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask);
    inline constexpr concepts::PieTensorLike auto &i_arctanh(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask);
    inline constexpr concepts::PieTensorLike auto &i_atanh(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask);
    inline constexpr concepts::PieTensorLike auto &i_sinc(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask);

} // namespace cpie::mpl::math

#endif