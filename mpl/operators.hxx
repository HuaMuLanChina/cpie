#ifndef CPI_MPL_OPERATOR_HXX
#define CPI_MPL_OPERATOR_HXX

#include "mpl/virtual_primary_template.hpp"

namespace cpie::mpl::operators
{
    // arithmetic binary
    constexpr concepts::PieExp auto operator+(const concepts::PieTensorLike auto &l, const concepts::PieTensorLike auto &r);
    constexpr concepts::PieExp auto operator-(const concepts::PieTensorLike auto &l, const concepts::PieTensorLike auto &r);
    constexpr concepts::PieExp auto operator*(const concepts::PieTensorLike auto &l, const concepts::PieTensorLike auto &r);
    constexpr concepts::PieExp auto operator/(const concepts::PieTensorLike auto &l, const concepts::PieTensorLike auto &r);
    constexpr concepts::PieExp auto operator%(const concepts::PieTensorLike auto &l, const concepts::PieTensorLike auto &r);

    // arithmetic unary
    constexpr concepts::PieExp auto operator-(const concepts::PieTensorLike auto &v);

    // arithmetic bitwise
    // T operator~(const T& a);
    // T operator&(const T& a, const T2& b);
    // T operator|(const T& a, const T2& b);
    // T operator^(const T& a, const T2& b);
    // T operator<<(const T& a, const T2& b);
    // T operator>>(const T& a, const T2& b);
} // namespace cpie::mpl::operator

#endif
