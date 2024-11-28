#ifndef CPIE_MPL_OPERATION_MATH_TRIGONOMETRIC_HXX
#define CPIE_MPL_OPERATION_MATH_TRIGONOMETRIC_HXX

#include "mpl/common_defines.hxx"
#include "mpl/virtual_primary_template.hxx"
#include "mpl/concepts.hxx"
#include "mpl/OPERATOR_PIPES.HXX"

//refer to https://en.cppreference.com/w/cpp/header/cmath
namespace cpie::mpl
{
    _NODISCARD inline constexpr concepts::PieExp auto x_sin(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_cos(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_tan(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_asin(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_acos(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_atan(const concepts::PieTensorLike auto &arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_atan2(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieExp auto x_sinc(const concepts::PieTensorLike auto &arg);

    inline constexpr concepts::PieTensorLike auto &i_sin(const concepts::PieTensorLike auto &arg);
    inline constexpr concepts::PieTensorLike auto &i_cos(const concepts::PieTensorLike auto &arg);
    inline constexpr concepts::PieTensorLike auto &i_tan(const concepts::PieTensorLike auto &arg);
    inline constexpr concepts::PieTensorLike auto &i_asin(const concepts::PieTensorLike auto &arg);
    inline constexpr concepts::PieTensorLike auto &i_acos(const concepts::PieTensorLike auto &arg);
    inline constexpr concepts::PieTensorLike auto &i_atan(const concepts::PieTensorLike auto &arg);
    inline constexpr concepts::PieTensorLike auto &i_sinc(const concepts::PieTensorLike auto &arg);

    inline constexpr concepts::PieTensorLike auto &i_sin(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask);
    inline constexpr concepts::PieTensorLike auto &i_cos(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask);
    inline constexpr concepts::PieTensorLike auto &i_tan(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask);
    inline constexpr concepts::PieTensorLike auto &i_asin(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask);
    inline constexpr concepts::PieTensorLike auto &i_acos(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask);
    inline constexpr concepts::PieTensorLike auto &i_atan(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask);
    inline constexpr concepts::PieTensorLike auto &i_sinc(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask);

    namespace operators::pipes
    {
        CPIE_MPL_PIPES_DEC(x_sin)
        CPIE_MPL_PIPES_DEC(x_cos)
        CPIE_MPL_PIPES_DEC(x_tan)
        CPIE_MPL_PIPES_DEC(x_asin)
        CPIE_MPL_PIPES_DEC(x_acos)
        CPIE_MPL_PIPES_DEC(x_atan)
        CPIE_MPL_PIPES_DEC(x_atan2)
        CPIE_MPL_PIPES_DEC(x_sinc)

        CPIE_MPL_PIPES_DEC(i_sin)
        CPIE_MPL_PIPES_DEC(i_cos)
        CPIE_MPL_PIPES_DEC(i_tan)
        CPIE_MPL_PIPES_DEC(i_asin)
        CPIE_MPL_PIPES_DEC(i_acos)
        CPIE_MPL_PIPES_DEC(i_atan)
        CPIE_MPL_PIPES_DEC(i_sinc)
    } // namespace operators::pipes
}

#endif