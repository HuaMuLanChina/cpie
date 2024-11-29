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
    inline constexpr concepts::PieTensorLikeRef auto &operator+=(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {
        return i_add(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
    }

    inline constexpr concepts::PieTensorLikeRef auto &operator-=(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {
        return i_subtract(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
    }

    inline constexpr concepts::PieTensorLikeRef auto &operator*=(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {
        return i_multiply(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
    }

    inline constexpr concepts::PieTensorLikeRef auto &operator/=(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {
        return i_divide(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
    }

    inline constexpr concepts::PieTensorLikeRef auto &operator%=(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {
        return i_mod(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
    }

    inline constexpr concepts::PieTensorLikeRef auto &operator&=(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {
        return i_bitwise_and(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
    }

    inline constexpr concepts::PieTensorLikeRef auto &operator|=(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {
        return i_bitwise_or(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
    }

    inline constexpr concepts::PieTensorLikeRef auto &operator^=(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {
        return i_bitwise_xor(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
    }

    inline constexpr concepts::PieTensorLikeRef auto &operator<<=(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {
        return i_bitwise_left_shift(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
    }

    inline constexpr concepts::PieTensorLikeRef auto &operator>>=(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {
        return i_bitwise_right_shift(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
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
    inline constexpr concepts::PieExp auto operator+(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {
        return x_add(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
    }

    inline constexpr concepts::PieExp auto operator-(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {
        return x_subtract(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
    }

    inline constexpr concepts::PieExp auto operator*(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {
        return x_multiply(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
    }

    inline constexpr concepts::PieExp auto operator/(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {
        return x_divide(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
    }

    inline constexpr concepts::PieExp auto operator%(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {
        return x_mod(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
    }

    inline constexpr concepts::PieExp auto operator-(concepts::PieTensorLikeRef auto &&arg)
    {
        return x_negative(static_cast<decltype(arg)>(arg));
    }

    inline constexpr concepts::PieExp auto operator~(concepts::PieTensorLikeRef auto &&arg)
    {
        return x_bitwise_not(static_cast<decltype(arg)>(arg));
    }

    inline constexpr concepts::PieExp auto operator&(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {
        return x_bitwise_and(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
    }

    inline constexpr concepts::PieExp auto operator|(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {
        return x_bitwise_or(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
    }
    inline constexpr concepts::PieExp auto operator^(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {
        return x_bitwise_xor(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
    }
    inline constexpr concepts::PieExp auto operator<<(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {
        return x_bitwise_left_shift(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
    }
    inline constexpr concepts::PieExp auto operator>>(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {
        return x_bitwise_right_shift(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
    }
#pragma endregion

#pragma region Logical operators
    /*
        refer to https://en.cppreference.com/w/cpp/language/operator_logical
        negation                bool operator!(const T &lhs);
        AND                     bool operator&&(const T &lhs, const T2 &rhs);
        inclusive OR            bool operator||(const T &lhs, const T2 &rhs);
    */
    inline constexpr concepts::PieBoolExp auto operator!(concepts::PieBoolTestalbeRef auto &&arg)
    {
        return x_logical_not(static_cast<decltype(arg)>(arg));
    }

    inline constexpr concepts::PieBoolExp auto operator&&(concepts::PieBoolTestalbeRef auto &&lhs, concepts::PieBoolTestalbeRef auto &&rhs)
    {
        return x_logical_and(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
    }

    inline constexpr concepts::PieBoolExp auto operator||(concepts::PieBoolTestalbeRef auto &&lhs, concepts::PieBoolTestalbeRef auto &&rhs)
    {
        return x_logical_or(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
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
    inline constexpr concepts::PieBoolExp auto operator==(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {
        return x_equal(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
    }

    inline constexpr concepts::PieBoolExp auto operator!=(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {

        return x_not_equal(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
    }

    inline constexpr concepts::PieBoolExp auto operator<(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {

        return x_less(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
    }

    inline constexpr concepts::PieBoolExp auto operator>(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {

        return x_greater(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
    }

    inline constexpr concepts::PieBoolExp auto operator<=(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {

        return x_less_equal(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
    }

    inline constexpr concepts::PieBoolExp auto operator>=(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {

        return x_greater_equal(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
    }

#pragma endregion
} // namespace cpie::mpl::operator