#include <numbers>
#include "mpl/common_concepts.hxx"
#include "mpl/algorithm/element_wise.hpp"

namespace cpie::mpl
{
    CPIE_EXP_FUNCTION_DEF_UNARY(sin)
    CPIE_EXP_FUNCTION_DEF_UNARY(cos)
    CPIE_EXP_FUNCTION_DEF_UNARY(tan)
    CPIE_EXP_FUNCTION_DEF_UNARY(asin)
    CPIE_EXP_FUNCTION_DEF_UNARY(acos)
    CPIE_EXP_FUNCTION_DEF_UNARY(atan)
    CPIE_EXP_FUNCTION_DEF_BINARY(atan2)

    inline constexpr concepts::PieExp auto x_sinc(concepts::PieTensorLikeRef auto &&arg)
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
            { return x == decltype(x){1} ? decltype(x){1} : std::sin(x * std::numbers::pi_v<decltype(x)>) / (x * std::numbers::pi_v<decltype(x)>); };
            return x_unary(static_cast<decltype(arg)>(arg), sinc);
        }
    }

    inline constexpr concepts::PieTensorLikeRef auto &i_sinc(concepts::PieTensorLikeRef auto &&arg)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            auto sinc = [](auto x)
            { return x == float{0} ? float{1} : std::sin(x * std::numbers::pi_v<float>) / (x * std::numbers::pi_v<float>); };
            inplace_element_wise_op(static_cast<decltype(arg)>(arg), sinc);
        }
        else
        {
            auto sinc = [](auto x)
            { return x == decltype(x){1} ? decltype(x){1} : std::sin(x * std::numbers::pi_v<decltype(x)>) / (x * std::numbers::pi_v<decltype(x)>); };
            inplace_element_wise_op(static_cast<decltype(arg)>(arg), sinc);
        }
        return arg;
    }

    inline constexpr concepts::PieTensorLikeRef auto &i_sinc_m(concepts::PieTensorLikeRef auto &&arg, concepts::PieMaskRef auto &&mask)
    {
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)
        {
            auto sinc = [](auto x)
            { return x == float{0} ? float{1} : std::sin(x * std::numbers::pi_v<float>) / (x * std::numbers::pi_v<float>); };
            inplace_element_wise_mop(static_cast<decltype(arg)>(arg), static_cast<decltype(mask)>(mask), sinc);
        }
        else
        {
            auto sinc = [](auto x)
            { return x == decltype(x){1} ? decltype(x){1} : std::sin(x * std::numbers::pi_v<decltype(x)>) / (x * std::numbers::pi_v<decltype(x)>); };
            inplace_element_wise_mop(static_cast<decltype(arg)>(arg), static_cast<decltype(mask)>(mask), sinc);
        }
        return arg;
    }

    CPIE_EXP_FUNCTION_DEF_UNARY_PIPE(sinc)
}