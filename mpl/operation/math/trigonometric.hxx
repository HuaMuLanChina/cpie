#ifndef CPIE_MPL_OPERATION_MATH_TRIGONOMETRIC_HXX
#define CPIE_MPL_OPERATION_MATH_TRIGONOMETRIC_HXX

#include "mpl/common_defines.hxx"
#include "mpl/virtual_primary_template.hxx"
#include "mpl/concepts.hxx"
#include "mpl/OPERATOR_PIPES.HXX"

// refer to https://en.cppreference.com/w/cpp/header/cmath
namespace cpie::mpl
{
    _NODISCARD inline constexpr concepts::PieExp auto x_sin(concepts::PieTensorLikeRef auto &&arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_cos(concepts::PieTensorLikeRef auto &&arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_tan(concepts::PieTensorLikeRef auto &&arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_asin(concepts::PieTensorLikeRef auto &&arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_acos(concepts::PieTensorLikeRef auto &&arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_atan(concepts::PieTensorLikeRef auto &&arg);
    _NODISCARD inline constexpr concepts::PieExp auto x_atan2(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs);
    _NODISCARD inline constexpr concepts::PieExp auto x_sinc(concepts::PieTensorLikeRef auto &&arg);

    inline constexpr concepts::PieTensorLikeRef auto &i_sin(concepts::PieTensorLikeRef auto &&arg);
    inline constexpr concepts::PieTensorLikeRef auto &i_cos(concepts::PieTensorLikeRef auto &&arg);
    inline constexpr concepts::PieTensorLikeRef auto &i_tan(concepts::PieTensorLikeRef auto &&arg);
    inline constexpr concepts::PieTensorLikeRef auto &i_asin(concepts::PieTensorLikeRef auto &&arg);
    inline constexpr concepts::PieTensorLikeRef auto &i_acos(concepts::PieTensorLikeRef auto &&arg);
    inline constexpr concepts::PieTensorLikeRef auto &i_atan(concepts::PieTensorLikeRef auto &&arg);
    inline constexpr concepts::PieTensorLikeRef auto &i_sinc(concepts::PieTensorLikeRef auto &&arg);

    inline constexpr concepts::PieTensorLikeRef auto &i_sin_m(concepts::PieTensorLikeRef auto &&arg, concepts::PieMaskRef auto &&mask);
    inline constexpr concepts::PieTensorLikeRef auto &i_cos_m(concepts::PieTensorLikeRef auto &&arg, concepts::PieMaskRef auto &&mask);
    inline constexpr concepts::PieTensorLikeRef auto &i_tan_m(concepts::PieTensorLikeRef auto &&arg, concepts::PieMaskRef auto &&mask);
    inline constexpr concepts::PieTensorLikeRef auto &i_asin_m(concepts::PieTensorLikeRef auto &&arg, concepts::PieMaskRef auto &&mask);
    inline constexpr concepts::PieTensorLikeRef auto &i_acos_m(concepts::PieTensorLikeRef auto &&arg, concepts::PieMaskRef auto &&mask);
    inline constexpr concepts::PieTensorLikeRef auto &i_atan_m(concepts::PieTensorLikeRef auto &&arg, concepts::PieMaskRef auto &&mask);
    inline constexpr concepts::PieTensorLikeRef auto &i_sinc_m(concepts::PieTensorLikeRef auto &&arg, concepts::PieMaskRef auto &&mask);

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

        CPIE_MPL_PIPES_DEC_INPLACE(i_sin)
        CPIE_MPL_PIPES_DEC_INPLACE(i_cos)
        CPIE_MPL_PIPES_DEC_INPLACE(i_tan)
        CPIE_MPL_PIPES_DEC_INPLACE(i_asin)
        CPIE_MPL_PIPES_DEC_INPLACE(i_acos)
        CPIE_MPL_PIPES_DEC_INPLACE(i_atan)
        CPIE_MPL_PIPES_DEC_INPLACE(i_sinc)

        CPIE_MPL_PIPES_DEC_INPLACE_MASK(i_sin_m)
        CPIE_MPL_PIPES_DEC_INPLACE_MASK(i_cos_m)
        CPIE_MPL_PIPES_DEC_INPLACE_MASK(i_tan_m)
        CPIE_MPL_PIPES_DEC_INPLACE_MASK(i_asin_m)
        CPIE_MPL_PIPES_DEC_INPLACE_MASK(i_acos_m)
        CPIE_MPL_PIPES_DEC_INPLACE_MASK(i_atan_m)
        CPIE_MPL_PIPES_DEC_INPLACE_MASK(i_sinc_m)
    } // namespace operators::pipes
}

#endif