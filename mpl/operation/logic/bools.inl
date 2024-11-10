#include "mpl/algorithm/element_wise.hpp"
#include "mpl/functional/binary/functional_op.hpp"
namespace cpie::mpl
{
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

        return x_binary<functional::binary::logical_xor>(lhs, rhs, );
    }

    inline constexpr concepts::PieBoolExp auto &i_logical_not(concepts::PieBoolTestalbe auto &arg)
    {
        inplace_element_wise_op<std::logical_not>(arg);
        return arg;
    }

    inline constexpr concepts::PieBoolExp auto &i_logical_not(concepts::PieBoolTestalbe auto &arg, const concepts::PieMask auto &mask);
    {
        inplace_element_wise_mop<std::logical_not>(arg, mask);
        return arg;
    }
} // namespace cpie::mpl