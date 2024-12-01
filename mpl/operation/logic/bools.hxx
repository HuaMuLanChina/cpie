#ifndef CPIE_MPL_OPERATION_LOGIC_BOOLS_HXX
#define CPIE_MPL_OPERATION_LOGIC_BOOLS_HXX

#include "mpl/concepts.hxx"
#include "mpl/operation/EXP_FUNCTION.HXX"

namespace cpie
{
    _NODISCARD inline constexpr concepts::PieBoolExp auto x_logical_not(concepts::PieBoolTestalbeRef auto &&arg);
    _NODISCARD inline constexpr concepts::PieBoolExp auto x_logical_and(concepts::PieBoolTestalbeRef auto &&lhs, concepts::PieBoolTestalbeRef auto &&rhs);
    _NODISCARD inline constexpr concepts::PieBoolExp auto x_logical_or(concepts::PieBoolTestalbeRef auto &&lhs, concepts::PieBoolTestalbeRef auto &&rhs);
    _NODISCARD inline constexpr concepts::PieBoolExp auto x_logical_xor(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs);

    inline constexpr concepts::PieBoolRef auto &i_logical_not(concepts::PieBoolTestalbeRef auto &&arg);
    inline constexpr concepts::PieBoolRef auto &i_logical_not_m(concepts::PieBoolTestalbeRef auto &&arg, concepts::PieMaskRef auto &&mask);

    template <typename T = double, T rtol = 1e-05, T atol = 1e-08, bool equal_nan = false>
    struct isclose_config;

    template <typename Tconfig = isclose_config<>>
    _NODISCARD inline constexpr concepts::PieBoolExp auto x_isclose(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs);

    namespace operators::pipes
    {
        CPIE_MPL_PIPES_DEC(x_logical_not)
        CPIE_MPL_PIPES_BINARY_DEC(x_logical_and)
        CPIE_MPL_PIPES_BINARY_DEC(x_logical_or)
        CPIE_MPL_PIPES_BINARY_DEC(x_logical_xor)

        CPIE_MPL_PIPES_DEC_INPLACE(i_logical_not)
        CPIE_MPL_PIPES_DEC_INPLACE_MASK(i_logical_not_m)

        CPIE_MPL_PIPES_BINARY_DEC_TARGS(x_isclose, typename Tconfig, Tconfig)
    }
    CPIE_EXP_FUNCTION_DEC_UNARY(isfinite)
    CPIE_EXP_FUNCTION_DEC_UNARY(isinf)
    CPIE_EXP_FUNCTION_DEC_UNARY(isnan)
    CPIE_EXP_FUNCTION_DEC_UNARY(isnormal)
    CPIE_EXP_FUNCTION_DEC_UNARY(signbit)
    CPIE_EXP_FUNCTION_DEC_BINARY(isunordered)

} // namespace cpie

#endif
