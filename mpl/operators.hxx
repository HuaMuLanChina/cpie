#ifndef CPI_MPL_OPERATOR_HXX
#define CPI_MPL_OPERATOR_HXX

#include "mpl/virtual_primary_template.hpp"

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
    _NODISCARD inline constexpr concepts::PieTensorLike auto &operator+=(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieTensorLike auto &operator-=(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieTensorLike auto &operator*=(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieTensorLike auto &operator/=(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieTensorLike auto &operator%=(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieTensorLike auto &operator&=(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieTensorLike auto &operator|=(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieTensorLike auto &operator^=(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieTensorLike auto &operator<<=(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieTensorLike auto &operator>>=(concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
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
    _NODISCARD inline constexpr concepts::PieExp auto operator+(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieExp auto operator-(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieExp auto operator*(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieExp auto operator/(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieExp auto operator%(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);

    // Unary minus  T operator-(const T& lhs);
    _NODISCARD inline constexpr concepts::PieExp auto operator-(const concepts::PieTensorLike auto &lhs);

    /*
        arithmetic bitwise
        Bitwise NOT              T operator~(const T& lhs);
        Bitwise AND              T operator&(const T& lhs, const T2& rhs);
        Bitwise OR               T operator|(const T& lhs, const T2& rhs);
        Bitwise XOR              T operator^(const T& lhs, const T2& rhs);
        Bitwise left shift       T operator<<(const T& lhs, const T2& rhs);
        Bitwise right shift      T operator>>(const T& lhs, const T2& rhs);
    */
    _NODISCARD inline constexpr concepts::PieExp auto operator~(const concepts::PieTensorLike auto &lhs);
    _NODISCARD inline constexpr concepts::PieExp auto operator&(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieExp auto operator|(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieExp auto operator^(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieExp auto operator<<(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieExp auto operator>>(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
#pragma endregion

#pragma region Logical operators
    /*
        refer to https://en.cppreference.com/w/cpp/language/operator_logical
        negation                bool operator!(const T &lhs);
        AND                     bool operator&&(const T &lhs, const T2 &rhs);
        inclusive OR            bool operator||(const T &lhs, const T2 &rhs);
    */
    _NODISCARD inline constexpr concepts::PieBoolExp auto operator!(const concepts::PieBoolTestalbe auto &arg);
    _NODISCARD inline constexpr concepts::PieBoolExp auto operator&&(const concepts::PieBoolTestalbe auto &lhs, const concepts::PieBoolTestalbe auto &rhs);
    _NODISCARD inline constexpr concepts::PieBoolExp auto operator||(const concepts::PieBoolTestalbe auto &lhs, const concepts::PieBoolTestalbe auto &rhs);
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
        // Three-way comparison            R operator<=>(const T& lhs, const U& rhs);
    */
    _NODISCARD inline constexpr concepts::PieBoolExp auto operator==(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieBoolExp auto operator!=(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieBoolExp auto operator<(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieBoolExp auto operator>(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieBoolExp auto operator<=(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    _NODISCARD inline constexpr concepts::PieBoolExp auto operator>=(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
    // _NODISCARD inline constexpr concepts::PieExp auto operator<=>(const concepts::PieTensorLike auto &lhs, const concepts::PieTensorLike auto &rhs);
#pragma endregion
} // namespace cpie::mpl::operator

#endif
