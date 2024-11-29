#include <numbers>
#include "mpl/common_concepts.hxx"
#include "mpl/algorithm/element_wise.hpp"

namespace cpie::mpl
{
    _NODISCARD inline constexpr concepts::PieExp auto x_sin(concepts::PieTensorLikeRef auto &&arg)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            return x_unary(static_cast<decltype(arg)>(arg), std::sinf);
        }
        else
        {
            return x_unary(static_cast<decltype(arg)>(arg), std::sinl);
        }
    }

    _NODISCARD inline constexpr concepts::PieExp auto x_cos(concepts::PieTensorLikeRef auto &&arg)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            return x_unary(static_cast<decltype(arg)>(arg), std::cosf);
        }
        else
        {
            return x_unary(static_cast<decltype(arg)>(arg), std::cosl);
        }
    }

    _NODISCARD inline constexpr concepts::PieExp auto x_tan(concepts::PieTensorLikeRef auto &&arg)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            return x_unary(static_cast<decltype(arg)>(arg), std::tanf);
        }
        else
        {
            return x_unary(static_cast<decltype(arg)>(arg), std::tanl);
        }
    }

    _NODISCARD inline constexpr concepts::PieExp auto x_asin(concepts::PieTensorLikeRef auto &&arg)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            return x_unary(static_cast<decltype(arg)>(arg), std::asinf);
        }
        else
        {
            return x_unary(static_cast<decltype(arg)>(arg), std::asinl);
        }
    }

    _NODISCARD inline constexpr concepts::PieExp auto x_acos(concepts::PieTensorLikeRef auto &&arg)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            return x_unary(static_cast<decltype(arg)>(arg), std::acosf);
        }
        else
        {
            return x_unary(static_cast<decltype(arg)>(arg), std::acosl);
        }
    }

    _NODISCARD inline constexpr concepts::PieExp auto x_atan(concepts::PieTensorLikeRef auto &&arg)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            return x_unary(static_cast<decltype(arg)>(arg), std::atanf);
        }
        else
        {
            return x_unary(static_cast<decltype(arg)>(arg), std::atanl);
        }
    }

    _NODISCARD inline constexpr concepts::PieExp auto x_atan2(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {
        if constexpr (concepts::PieSinglePre<std::common_type_t<value_type_t<decltype(lhs)>, value_type_t<decltype(rhs)>>>)
        {
            return x_binary(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs), std::atan2f);
        }
        else
        {
            return x_binary(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs), std::atan2l);
        }
    }

    _NODISCARD inline constexpr concepts::PieExp auto x_sinc(concepts::PieTensorLikeRef auto &&arg)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            auto sinc = [](auto x)
            { return x == float{0} ? float{1} : std::sin(x * std::numbers::pi_v<float>) / (x * std::numbers::pi_v<float>); };
            return x_unary(static_cast<decltype(arg)>(arg), sinc);
        }
        else
        {
            auto sinc = [](auto x)
            { return x == decltype(0){1} ? decltype(x){1} : std::sin(x * std::numbers::pi_v<decltype(x)>) / (x * std::numbers::pi_v<decltype(x)>); };
            return x_unary(static_cast<decltype(arg)>(arg), sinc);
        }
    }

    inline constexpr concepts::PieTensorLikeRef auto &i_sin(concepts::PieTensorLikeRef auto &&arg)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            alg::inplace_element_wise_op(static_cast<decltype(arg)>(arg), std::sinf);
        }
        else
        {
            alg::inplace_element_wise_op(static_cast<decltype(arg)>(arg), std::sinl);
        }
        return arg;
    }

    inline constexpr concepts::PieTensorLikeRef auto &i_cos(concepts::PieTensorLikeRef auto &&arg)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            alg::inplace_element_wise_op(static_cast<decltype(arg)>(arg), std::cosf);
        }
        else
        {
            alg::inplace_element_wise_op(static_cast<decltype(arg)>(arg), std::cosl);
        }
        return arg;
    }

    inline constexpr concepts::PieTensorLikeRef auto &i_tan(concepts::PieTensorLikeRef auto &&arg)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            alg::inplace_element_wise_op(static_cast<decltype(arg)>(arg), std::tanf);
        }
        else
        {
            alg::inplace_element_wise_op(static_cast<decltype(arg)>(arg), std::tanl);
        }
        return arg;
    }

    inline constexpr concepts::PieTensorLikeRef auto &i_asin(concepts::PieTensorLikeRef auto &&arg)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            alg::inplace_element_wise_op(static_cast<decltype(arg)>(arg), std::asinf);
        }
        else
        {
            alg::inplace_element_wise_op(static_cast<decltype(arg)>(arg), std::asinl);
        }
        return arg;
    }

    inline constexpr concepts::PieTensorLikeRef auto &i_acos(concepts::PieTensorLikeRef auto &&arg)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            alg::inplace_element_wise_op(static_cast<decltype(arg)>(arg), std::acosf);
        }
        else
        {
            alg::inplace_element_wise_op(static_cast<decltype(arg)>(arg), std::acosl);
        }
        return arg;
    }

    inline constexpr concepts::PieTensorLikeRef auto &i_atan(concepts::PieTensorLikeRef auto &&arg)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            alg::inplace_element_wise_op(static_cast<decltype(arg)>(arg), std::atanf);
        }
        else
        {
            alg::inplace_element_wise_op(static_cast<decltype(arg)>(arg), std::atanl);
        }
        return arg;
    }

    inline constexpr concepts::PieTensorLikeRef auto &i_sinc(concepts::PieTensorLikeRef auto &&arg)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            auto sinc = [](auto x)
            { return x == 0 ? 1 : std::sin(x * std::numbers::pi_v<float>) / x * std::numbers::pi_v<float>; };
            inplace_element_wise_op(static_cast<decltype(arg)>(arg), sinc);
        }
        else
        {
            auto sinc = [](auto x)
            { return x == 0 ? 1 : std::sin(x * std::numbers::pi_v<decltype(x)>) / x * std::numbers::pi_v<decltype(x)>; };
            inplace_element_wise_op(static_cast<decltype(arg)>(arg), sinc);
        }
        return arg;
    }

    inline constexpr concepts::PieTensorLikeRef auto &i_sin_m(concepts::PieTensorLikeRef auto &&arg, concepts::PieMaskRef auto &&mask)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            alg::inplace_element_wise_mop(static_cast<decltype(arg)>(arg), static_cast<decltype(mask)>(mask), std::sinf);
        }
        else
        {
            alg::inplace_element_wise_mop(static_cast<decltype(arg)>(arg), static_cast<decltype(mask)>(mask), std::sinl);
        }
        return arg;
    }

    inline constexpr concepts::PieTensorLikeRef auto &i_cos_m(concepts::PieTensorLikeRef auto &&arg, concepts::PieMaskRef auto &&mask)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            alg::inplace_element_wise_mop(static_cast<decltype(arg)>(arg), static_cast<decltype(mask)>(mask), std::cosf);
        }
        else
        {
            alg::inplace_element_wise_mop(static_cast<decltype(arg)>(arg), static_cast<decltype(mask)>(mask), std::cosl);
        }
        return arg;
    }

    inline constexpr concepts::PieTensorLikeRef auto &i_tan_m(concepts::PieTensorLikeRef auto &&arg, concepts::PieMaskRef auto &&mask)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            alg::inplace_element_wise_mop(static_cast<decltype(arg)>(arg), static_cast<decltype(mask)>(mask), std::tanf);
        }
        else
        {
            alg::inplace_element_wise_mop(static_cast<decltype(arg)>(arg), static_cast<decltype(mask)>(mask), std::tanl);
        }
        return arg;
    }

    inline constexpr concepts::PieTensorLikeRef auto &i_asin_m(concepts::PieTensorLikeRef auto &&arg, concepts::PieMaskRef auto &&mask)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            alg::inplace_element_wise_mop(static_cast<decltype(arg)>(arg), static_cast<decltype(mask)>(mask), std::asinf);
        }
        else
        {
            alg::inplace_element_wise_mop(static_cast<decltype(arg)>(arg), static_cast<decltype(mask)>(mask), std::asinl);
        }
        return arg;
    }

    inline constexpr concepts::PieTensorLikeRef auto &i_acos_m(concepts::PieTensorLikeRef auto &&arg, concepts::PieMaskRef auto &&mask)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            alg::inplace_element_wise_mop(static_cast<decltype(arg)>(arg), static_cast<decltype(mask)>(mask), std::acosf);
        }
        else
        {
            alg::inplace_element_wise_mop(static_cast<decltype(arg)>(arg), static_cast<decltype(mask)>(mask), std::acosl);
        }
        return arg;
    }

    inline constexpr concepts::PieTensorLikeRef auto &i_atan_m(concepts::PieTensorLikeRef auto &&arg, concepts::PieMaskRef auto &&mask)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            alg::inplace_element_wise_mop(static_cast<decltype(arg)>(arg), static_cast<decltype(mask)>(mask), std::atanf);
        }
        else
        {
            alg::inplace_element_wise_mop(static_cast<decltype(arg)>(arg), static_cast<decltype(mask)>(mask), std::atanl);
        }
        return arg;
    }

    inline constexpr concepts::PieTensorLikeRef auto &i_sinc_m(concepts::PieTensorLikeRef auto &&arg, concepts::PieMaskRef auto &&mask)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            auto sinc = [](auto x)
            { return x == 0 ? 1 : std::sin(x * std::numbers::pi_v<float>) / x * std::numbers::pi_v<float>; };
            inplace_element_wise_mop(static_cast<decltype(arg)>(arg), static_cast<decltype(mask)>(mask), sinc);
        }
        else
        {
            auto sinc = [](auto x)
            { return x == 0 ? 1 : std::sin(x * std::numbers::pi_v<decltype(x)>) / x * std::numbers::pi_v<decltype(x)>; };
            inplace_element_wise_mop(static_cast<decltype(arg)>(arg), static_cast<decltype(mask)>(mask), sinc);
        }
        return arg;
    }

    namespace operators::pipes
    {
        CPIE_MPL_PIPES_DEF(x_sin)
        CPIE_MPL_PIPES_DEF(x_cos)
        CPIE_MPL_PIPES_DEF(x_tan)
        CPIE_MPL_PIPES_DEF(x_asin)
        CPIE_MPL_PIPES_DEF(x_acos)
        CPIE_MPL_PIPES_DEF(x_atan)
        CPIE_MPL_PIPES_DEF(x_atan2)
        CPIE_MPL_PIPES_DEF(x_sinc)

        CPIE_MPL_PIPES_DEF_INPLACE(i_sin)
        CPIE_MPL_PIPES_DEF_INPLACE(i_cos)
        CPIE_MPL_PIPES_DEF_INPLACE(i_tan)
        CPIE_MPL_PIPES_DEF_INPLACE(i_asin)
        CPIE_MPL_PIPES_DEF_INPLACE(i_acos)
        CPIE_MPL_PIPES_DEF_INPLACE(i_atan)
        CPIE_MPL_PIPES_DEF_INPLACE(i_sinc)

        CPIE_MPL_PIPES_DEF_INPLACE_MASK(i_sin_m)
        CPIE_MPL_PIPES_DEF_INPLACE_MASK(i_cos_m)
        CPIE_MPL_PIPES_DEF_INPLACE_MASK(i_tan_m)
        CPIE_MPL_PIPES_DEF_INPLACE_MASK(i_asin_m)
        CPIE_MPL_PIPES_DEF_INPLACE_MASK(i_acos_m)
        CPIE_MPL_PIPES_DEF_INPLACE_MASK(i_atan_m)
        CPIE_MPL_PIPES_DEF_INPLACE_MASK(i_sinc_m)

    } // namespace operators::pipes

}