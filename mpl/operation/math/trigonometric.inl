#include <numbers>
#include "mpl/common_concepts.hxx"
#include "mpl/algorithm/element_wise.hpp"

namespace cpie::mpl
{
    _NODISCARD inline constexpr concepts::PieExp auto x_sin(const concepts::PieTensorLike auto &arg)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            return x_unary(arg, std::sinf);
        }
        else
        {
            return x_unary(arg, std::sinl);
        }
    }

    _NODISCARD inline constexpr concepts::PieExp auto x_cos(const concepts::PieTensorLike auto &arg)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            return x_unary(arg, std::cosf);
        }
        else
        {
            return x_unary(arg, std::cosl);
        }
    }

    _NODISCARD inline constexpr concepts::PieExp auto x_tan(const concepts::PieTensorLike auto &arg)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            return x_unary(arg, std::tanf);
        }
        else
        {
            return x_unary(arg, std::tanl);
        }
    }

    _NODISCARD inline constexpr concepts::PieExp auto x_asin(const concepts::PieTensorLike auto &arg)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            return x_unary(arg, std::asinf);
        }
        else
        {
            return x_unary(arg, std::asinl);
        }
    }

    _NODISCARD inline constexpr concepts::PieExp auto x_acos(const concepts::PieTensorLike auto &arg)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            return x_unary(arg, std::acosf);
        }
        else
        {
            return x_unary(arg, std::acosl);
        }
    }

    _NODISCARD inline constexpr concepts::PieExp auto x_atan(const concepts::PieTensorLike auto &arg)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            return x_unary(arg, std::atanf);
        }
        else
        {
            return x_unary(arg, std::atanl);
        }
    }

    _NODISCARD inline constexpr concepts::PieExp auto x_atan2(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        if constexpr (concepts::PieSinglePre<std::common_type_t<value_type_t<decltype(lhs)>, value_type_t<decltype(rhs)>>>)
        {
            return x_binary(lhs, rhs, std::atan2f);
        }
        else
        {
            return x_binary(lhs, rhs, std::atan2l);
        }
    }

    _NODISCARD inline constexpr concepts::PieExp auto x_sinc(const concepts::PieTensorLike auto &arg)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            auto sinc = [](auto x)
            { return x == 0 ? 1 : std::sin(x * std::numbers::pi_v<float>) / x * std::numbers::pi_v<float>; };
            return x_unary(arg, sinc);
        }
        else
        {
            auto sinc = [](auto x)
            { return x == 0 ? 1 : std::sin(x * std::numbers::pi_v<decltype(x)>) / x * std::numbers::pi_v<decltype(x)>; };
            return x_unary(arg, sinc);
        }
    }

    inline constexpr concepts::PieTensorLike auto &i_sin(const concepts::PieTensorLike auto &arg)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            alg::inplace_element_wise_op(arg, std::sinf);
        }
        else
        {
            alg::inplace_element_wise_op(arg, std::sinl);
        }
        return arg;
    }

    inline constexpr concepts::PieTensorLike auto &i_cos(const concepts::PieTensorLike auto &arg)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            alg::inplace_element_wise_op(arg, std::cosf);
        }
        else
        {
            alg::inplace_element_wise_op(arg, std::cosl);
        }
        return arg;
    }

    inline constexpr concepts::PieTensorLike auto &i_tan(const concepts::PieTensorLike auto &arg)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            alg::inplace_element_wise_op(arg, std::tanf);
        }
        else
        {
            alg::inplace_element_wise_op(arg, std::tanl);
        }
        return arg;
    }

    inline constexpr concepts::PieTensorLike auto &i_asin(const concepts::PieTensorLike auto &arg)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            alg::inplace_element_wise_op(arg, std::asinf);
        }
        else
        {
            alg::inplace_element_wise_op(arg, std::asinl);
        }
        return arg;
    }

    inline constexpr concepts::PieTensorLike auto &i_acos(const concepts::PieTensorLike auto &arg)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            alg::inplace_element_wise_op(arg, std::acosf);
        }
        else
        {
            alg::inplace_element_wise_op(arg, std::acosl);
        }
        return arg;
    }

    inline constexpr concepts::PieTensorLike auto &i_atan(const concepts::PieTensorLike auto &arg)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            alg::inplace_element_wise_op(arg, std::atanf);
        }
        else
        {
            alg::inplace_element_wise_op(arg, std::atanl);
        }
        return arg;
    }

    inline constexpr concepts::PieTensorLike auto &i_sinc(const concepts::PieTensorLike auto &arg)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            auto sinc = [](auto x)
            { return x == 0 ? 1 : std::sin(x * std::numbers::pi_v<float>) / x * std::numbers::pi_v<float>; };
            inplace_element_wise_op(arg, sinc);
        }
        else
        {
            auto sinc = [](auto x)
            { return x == 0 ? 1 : std::sin(x * std::numbers::pi_v<decltype(x)>) / x * std::numbers::pi_v<decltype(x)>; };
            inplace_element_wise_op(arg, sinc);
        }
        return arg;
    }

    inline constexpr concepts::PieTensorLike auto &i_sin(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            alg::inplace_element_wise_mop(arg, mask, std::sinf);
        }
        else
        {
            alg::inplace_element_wise_mop(arg, mask, std::sinl);
        }
        return arg;
    }

    inline constexpr concepts::PieTensorLike auto &i_cos(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            alg::inplace_element_wise_mop(arg, mask, std::cosf);
        }
        else
        {
            alg::inplace_element_wise_mop(arg, mask, std::cosl);
        }
        return arg;
    }

    inline constexpr concepts::PieTensorLike auto &i_tan(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            alg::inplace_element_wise_mop(arg, mask, std::tanf);
        }
        else
        {
            alg::inplace_element_wise_mop(arg, mask, std::tanl);
        }
        return arg;
    }

    inline constexpr concepts::PieTensorLike auto &i_asin(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            alg::inplace_element_wise_mop(arg, mask, std::asinf);
        }
        else
        {
            alg::inplace_element_wise_mop(arg, mask, std::asinl);
        }
        return arg;
    }

    inline constexpr concepts::PieTensorLike auto &i_acos(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            alg::inplace_element_wise_mop(arg, mask, std::acosf);
        }
        else
        {
            alg::inplace_element_wise_mop(arg, mask, std::acosl);
        }
        return arg;
    }

    inline constexpr concepts::PieTensorLike auto &i_atan(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            alg::inplace_element_wise_mop(arg, mask, std::atanf);
        }
        else
        {
            alg::inplace_element_wise_mop(arg, mask, std::atanl);
        }
        return arg;
    }

    inline constexpr concepts::PieTensorLike auto &i_sinc(const concepts::PieTensorLike auto &arg, const concepts::PieMask auto &mask)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            auto sinc = [](auto x)
            { return x == 0 ? 1 : std::sin(x * std::numbers::pi_v<float>) / x * std::numbers::pi_v<float>; };
            inplace_element_wise_mop(arg, mask, sinc);
        }
        else
        {
            auto sinc = [](auto x)
            { return x == 0 ? 1 : std::sin(x * std::numbers::pi_v<decltype(x)>) / x * std::numbers::pi_v<decltype(x)>; };
            inplace_element_wise_mop(arg, mask, sinc);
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

        CPIE_MPL_PIPES_DEF(i_sin)
        CPIE_MPL_PIPES_DEF(i_cos)
        CPIE_MPL_PIPES_DEF(i_tan)
        CPIE_MPL_PIPES_DEF(i_asin)
        CPIE_MPL_PIPES_DEF(i_acos)
        CPIE_MPL_PIPES_DEF(i_atan)
        CPIE_MPL_PIPES_DEF(i_sinc)
    } // namespace operators::pipes

}