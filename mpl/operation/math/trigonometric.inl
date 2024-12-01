#include <numbers>
#include "mpl/common_concepts.hxx"
#include "mpl/algorithm/element_wise.hpp"

namespace cpie
{
    namespace details
    {
        template <typename _Ty>
        struct sincT
        {
            _NODISCARD constexpr auto operator()(const _Ty &_Oprand) const
            {
                if constexpr (concepts::PieSinglePre<_Ty>)
                {
                    return _Oprand == 0 ? float{1} : std::sin(_Oprand * std::numbers::pi_v<float>) / (_Oprand * std::numbers::pi_v<float>);
                }
                else
                {
                    return _Oprand == 0 ? _Ty{1} : std::sin(_Oprand * std::numbers::pi_v<_Ty>) / (_Oprand * std::numbers::pi_v<_Ty>);
                }
            }
        };

    } // namespace details

    CPIE_EXP_FUNCTION_DEF_UNARY(sin)
    CPIE_EXP_FUNCTION_DEF_UNARY(cos)
    CPIE_EXP_FUNCTION_DEF_UNARY(tan)
    CPIE_EXP_FUNCTION_DEF_UNARY(asin)
    CPIE_EXP_FUNCTION_DEF_UNARY(acos)
    CPIE_EXP_FUNCTION_DEF_UNARY(atan)
    CPIE_EXP_FUNCTION_DEF_BINARY(atan2)
    CPIE_EXP_FUNCTION_DEF_UNARY_T(sinc, cpie::details::sincT)
}