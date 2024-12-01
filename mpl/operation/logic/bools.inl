#include "mpl/algorithm/element_wise.hpp"
#include "mpl/functional/binary/functional_op.hpp"
namespace cpie
{
    namespace details
    {
        template <typename Tconfig>
        struct isclostT;

        template <typename T, T rtol, T atol>
        struct isclostT<isclose_config<T, rtol, atol, false>>
        {
            // absolute(a - b) <= (atol + rtol * absolute(b))
            template <typename _Tu, typename _Tv>
            _NODISCARD constexpr bool operator()(const _Tu &_Left, const _Tv &_Right) const
            {
                // return std::abs(_Left - _Right) < (atol + rtol * std::abs(_Right));
                return (_Left > _Right ? _Left - _Right : _Right - _Left) < (atol + rtol * (_Right > 0 ? _Right : -_Right));
            }
        };

        template <typename T, T rtol, T atol>
        struct isclostT<isclose_config<T, rtol, atol, true>>
        {
            // absolute(a - b) <= (atol + rtol * absolute(b)) and NaN == NaN return true
            template <typename _Tu, typename _Tv>
            _NODISCARD constexpr bool operator()(const _Tu &_Left, const _Tv &_Right) const
            {
                if (std::isnan(_Left) && std::isnan(_Right))
                    return true;
                return (_Left > _Right ? _Left - _Right : _Right - _Left) < (atol + rtol * (_Right > 0 ? _Right : -_Right));
                // return std::abs(_Left - _Right) < (atol + rtol * std::abs(_Right));
            }
        };
    } // namespace details

    /*
        refer to https://en.cppreference.com/w/cpp/utility/functional#Transparent_function_objects
    */

    inline constexpr concepts::PieBoolExp auto x_logical_not(concepts::PieBoolTestalbeRef auto &&arg)
    {
        return x_unary<std::logical_not>(static_cast<decltype(arg)>(arg));
    }

    inline constexpr concepts::PieBoolExp auto x_logical_and(concepts::PieBoolTestalbeRef auto &&lhs, concepts::PieBoolTestalbeRef auto &&rhs)
    {
        return x_binary(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs), std::logical_and<void>{});
    }

    inline constexpr concepts::PieBoolExp auto x_logical_or(concepts::PieBoolTestalbeRef auto &&lhs, concepts::PieBoolTestalbeRef auto &&rhs)
    {

        return x_binary(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs), std::logical_or<void>{});
    }

    inline constexpr concepts::PieBoolExp auto x_logical_xor(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {

        return x_binary<functional::binary::logical_xor>(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
    }

    inline constexpr concepts::PieBoolRef auto &i_logical_not(concepts::PieBoolTestalbeRef auto &&arg)
    {
        alg::inplace_element_wise_op<std::logical_not>(static_cast<decltype(arg)>(arg));
        return arg;
    }

    inline constexpr concepts::PieBoolRef auto &i_logical_not_m(concepts::PieBoolTestalbeRef auto &&arg, concepts::PieMaskRef auto &&mask)
    {
        alg::inplace_element_wise_mop<std::logical_not>(static_cast<decltype(arg)>(arg), static_cast<decltype(mask)>(mask));
        return arg;
    }

    template <typename Tconfig>
    _NODISCARD inline constexpr concepts::PieBoolExp auto x_isclose(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {
        return x_binary(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs), details::isclostT<Tconfig>{});
    }

    namespace operators::pipes
    {
        CPIE_MPL_PIPES_DEF(x_logical_not)
        CPIE_MPL_PIPES_BINARY_DEF(x_logical_and)
        CPIE_MPL_PIPES_BINARY_DEF(x_logical_or)
        CPIE_MPL_PIPES_BINARY_DEF(x_logical_xor)

        CPIE_MPL_PIPES_DEF_INPLACE(i_logical_not)
        CPIE_MPL_PIPES_DEF_INPLACE_MASK(i_logical_not_m)

        CPIE_MPL_PIPES_BINARY_DEF_TARGS(x_isclose, typename Tconfig, Tconfig)
    }

    CPIE_EXP_FUNCTION_DEF_UNARY_T(isfinite, functional::unary::isfinite)
    CPIE_EXP_FUNCTION_DEF_UNARY_T(isinf, functional::unary::isinf)
    CPIE_EXP_FUNCTION_DEF_UNARY_T(isnan, functional::unary::isnan)
    CPIE_EXP_FUNCTION_DEF_UNARY_T(isnormal, functional::unary::isnormal)
    CPIE_EXP_FUNCTION_DEF_UNARY_T(signbit, functional::unary::signbit)
    CPIE_EXP_FUNCTION_DEF_BINARY_T(isunordered, functional::binary::isunordered)
} // namespace cpie