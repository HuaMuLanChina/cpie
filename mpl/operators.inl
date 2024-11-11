// #include "mpl/tensor.hpp"
#include "mpl/op_math.hpp"
#include "mpl/op_bit.hpp"
#include "mpl/op_logic.hpp"

namespace cpie::mpl::operators
{
#pragma region Assignment operators
    /*
    refer to https://en.cppreference.com/w/cpp/language/operator_assignment
    addition assignment             T& operator +=(T& lhs, const T2& rhs);
    subtraction assignment          T& operator -=(T& lhs, const T2& rhs);
    multiplication assignment       T& operator *=(T& lhs, const T2& rhs);
    division assignment             T& operator /=(T& lhs, const T2& rhs);
    remainder assignment            T& operator %=(T& lhs, const T2& rhs);
    bitwise AND assignment          T& operator &=(T& lhs, const T2& rhs);
    bitwise OR assignment           T& operator |=(T& lhs, const T2& rhs);
    bitwise XOR assignment          T& operator ^=(T& lhs, const T2& rhs);
    bitwise left shift assignment   T& operator <<=(T& lhs, const T2& rhs);
    bitwise right shift assignment  T& operator >>=(T& lhs, const T2& rhs);
    */
    _NODISCARD inline constexpr concepts::PieTensorLike auto &operator+=(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        return i_add(lhs, rhs);
    }

    _NODISCARD inline constexpr concepts::PieTensorLike auto &operator-=(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        return i_subtract(lhs, rhs);
    }

    _NODISCARD inline constexpr concepts::PieTensorLike auto &operator*=(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        return i_multiply(lhs, rhs);
    }

    _NODISCARD inline constexpr concepts::PieTensorLike auto &operator/=(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        return i_divide(lhs, rhs);
    }

    _NODISCARD inline constexpr concepts::PieTensorLike auto &operator%=(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        return i_mod(lhs, rhs);
    }

    _NODISCARD inline constexpr concepts::PieTensorLike auto &operator&=(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        return i_bitwise_and(lhs, rhs);
    }

    _NODISCARD inline constexpr concepts::PieTensorLike auto &operator|=(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        return i_bitwise_or(lhs, rhs);
    }

    _NODISCARD inline constexpr concepts::PieTensorLike auto &operator^=(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        return i_bitwise_xor(lhs, rhs);
    }

    _NODISCARD inline constexpr concepts::PieTensorLike auto &operator<<=(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        return i_bitwise_left_shift(lhs, rhs);
    }

    _NODISCARD inline constexpr concepts::PieTensorLike auto &operator>>=(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        return i_bitwise_right_shift(lhs, rhs);
    }

#pragma endregion

#pragma region Arithmetic operators
    /*
        refer to https://en.cppreference.com/w/cpp/language/operator_arithmetic
        Addition                    T operator+(const T& lhs, const T2& rhs);
        Subtraction                 T operator-(const T& lhs, const T2& rhs);
        Multiplication              T operator*(const T& lhs, const T2& rhs);
        Division                    T operator/(const T& lhs, const T2& rhs);
        Remainder                   T operator%(const T& lhs, const T2& rhs);
    */
    inline constexpr concepts::PieExp auto operator+(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        return x_add(lhs, rhs);
    }

    inline constexpr concepts::PieExp auto operator-(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        return x_subtract(lhs, rhs);
    }

    inline constexpr concepts::PieExp auto operator*(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        return x_multiply(lhs, rhs);
    }

    inline constexpr concepts::PieExp auto operator/(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        return x_divide(lhs, rhs);
    }

    inline constexpr concepts::PieExp auto operator%(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        return x_mod(lhs, rhs);
    }

    inline constexpr concepts::PieExp auto operator-(const concepts::PieTensorLike auto &lhs)
    {
        return x_negative(lhs);
    }

    _NODISCARD inline constexpr concepts::PieExp auto operator~(const concepts::PieTensorLike auto &lhs)
    {
        return x_bitwise_not(lhs);
    }

    _NODISCARD inline constexpr concepts::PieExp auto operator&(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        return x_bitwise_and(lhs, rhs);
    }

    _NODISCARD inline constexpr concepts::PieExp auto operator|(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        return x_bitwise_or(lhs, rhs);
    }
    _NODISCARD inline constexpr concepts::PieExp auto operator^(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        return x_bitwise_xor(lhs, rhs);
    }
    _NODISCARD inline constexpr concepts::PieExp auto operator<<(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        return x_bitwise_left_shift(lhs, rhs);
    }
    _NODISCARD inline constexpr concepts::PieExp auto operator>>(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs)
    {
        return x_bitwise_right_shift(lhs, rhs);
    }
#pragma endregion

#pragma region Logical operators
    /*
        refer to https://en.cppreference.com/w/cpp/language/operator_logical
        negation                bool operator!(const T &lhs);
        AND                     bool operator&&(const T &lhs, const T2 &rhs);
        inclusive OR            bool operator||(const T &lhs, const T2 &rhs);
    */
    _NODISCARD inline constexpr concepts::PieBoolExp auto operator!(const concepts::PieBoolTestalbe auto &arg)
    {
        return x_logical_not(arg);
    }

    _NODISCARD inline constexpr concepts::PieBoolExp auto operator&&(const concepts::PieBoolTestalbe auto &lhs, const concepts::PieBoolTestalbe auto &rhs)
    {
        return x_logical_and(lhs, rhs);
    }

    _NODISCARD inline constexpr concepts::PieBoolExp auto operator||(const concepts::PieBoolTestalbe auto &lhs, const concepts::PieBoolTestalbe auto &rhs)
    {
        return x_logical_or(lhs, rhs);
    }

#pragma endregion

#pragma region Comparison operators
    /*
        refer to https://en.cppreference.com/w/cpp/language/operator_comparison
        Equal to                        bool operator==(const T& lhs, const U& rhs);
        Not equal to                    bool operator!=(const T& lhs, const U& rhs);
        Less than                       bool operator<(const T& lhs, const U& rhs);
        Greater than                    bool operator>(const T& lhs, const U& rhs);
        Less than or equal to           bool operator<=(const T& lhs, const U& rhs);
        Greater than or equal to        bool operator>=(const T& lhs, const U& rhs);
    */
    _NODISCARD inline constexpr concepts::PieBoolExp auto operator==(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs){
        return x_equal(lhs,rhs);
    }

    _NODISCARD inline constexpr concepts::PieBoolExp auto operator!=(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs){

        return x_not_equal(lhs,rhs);
    }

    _NODISCARD inline constexpr concepts::PieBoolExp auto operator<(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs){

        return x_less(lhs,rhs);
    }

    _NODISCARD inline constexpr concepts::PieBoolExp auto operator>(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs){

        return x_greater(lhs,rhs);
    }

    _NODISCARD inline constexpr concepts::PieBoolExp auto operator<=(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs){

        return x_less_equal(lhs,rhs);
    }

    _NODISCARD inline constexpr concepts::PieBoolExp auto operator>=(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs){

        return x_greater_equal(lhs,rhs);
    }

#pragma endregion
} // namespace cpie::mpl::operator