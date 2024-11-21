#include "mpl/algorithm/element_wise.hpp"
#include "mpl/functional/binary/functional_op.hpp"
namespace cpie::mpl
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

    inline constexpr concepts::PieBoolExp auto x_logical_not(const concepts::PieBoolTestalbe auto &arg)
    {
        return x_unary<std::logical_not>(arg);
    }

    inline constexpr concepts::PieBoolExp auto x_logical_and(const concepts::PieBoolTestalbe auto &lhs, const concepts::PieBoolTestalbe auto &rhs)
    {
        return x_binary(lhs, rhs, std::logical_and<void>{});
    }

    inline constexpr concepts::PieBoolExp auto x_logical_or(const concepts::PieBoolTestalbe auto &lhs, const concepts::PieBoolTestalbe auto &rhs)
    {

        return x_binary(lhs, rhs, std::logical_or<void>{});
    }

    inline constexpr concepts::PieBoolExp auto x_logical_xor(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {

        return x_binary<functional::binary::logical_xor>(lhs, rhs);
    }

    inline constexpr concepts::PieBoolExp auto &i_logical_not(concepts::PieBoolTestalbe auto &arg)
    {
        inplace_element_wise_op<std::logical_not>(arg);
        return arg;
    }

    inline constexpr concepts::PieBoolExp auto &i_logical_not(concepts::PieBoolTestalbe auto &arg, const concepts::PieMask auto &mask)
    {
        inplace_element_wise_mop<std::logical_not>(arg, mask);
        return arg;
    }

    template <typename Tconfig>
    _NODISCARD inline constexpr concepts::PieBoolExp auto x_isclose(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        return x_binary(lhs, rhs, details::isclostT<Tconfig>{});
    }

} // namespace cpie::mpl