#ifndef PIE_GEOMETRY_MPL_MATH_TENSOR_FUNCTIONAL_OP_HPP
#define PIE_GEOMETRY_MPL_MATH_TENSOR_FUNCTIONAL_OP_HPP

// #ifdef __cpp_lib_format
#include <format>
// #endif
#include <cmath>

#include <numeric>

namespace cpie::mpl::functional::binary
{
    template <typename _Ty, template <typename> class _Tbinary>
    struct flip
    {
        _Tbinary<_Ty> binary;
        _NODISCARD constexpr _Ty operator()(const _Ty &lhs, const _Ty &rhs) const
        {
            return binary(rhs, lhs);
        }
    };

    template <typename _Ty>
    struct pick_1st
    {
        _NODISCARD constexpr _Ty operator()(const _Ty &lhs, const _Ty &rhs) const
        {
            return lhs;
        }
    };

    template <typename _Ty>
    struct pick_2nd
    {
        _NODISCARD constexpr _Ty operator()(const _Ty &lhs, const _Ty &rhs) const
        {
            return rhs;
        }
    };

    template <typename _Ty>
    struct max
    {
        _NODISCARD constexpr _Ty operator()(const _Ty &lhs, const _Ty &rhs) const
        {
            return lhs > rhs ? lhs : rhs;
        }
    };

    template <typename _Ty>
    struct min
    {
        _NODISCARD constexpr _Ty operator()(const _Ty &lhs, const _Ty &rhs) const
        {
            return lhs > rhs ? rhs : lhs;
        }
    };

    template <typename _Ty>
    struct power
    {
        _NODISCARD constexpr auto operator()(const _Ty &lhs, const _Ty &rhs) const
        {
            return std::pow(lhs, rhs);
        }
    };

#pragma region pedicate
    template <typename _Ty>
    struct greater
    {
        _NODISCARD constexpr auto operator()(const _Ty &lhs, const _Ty &rhs) const
        {
            return lhs > rhs;
        }
    };

    template <concepts::PieFloating _Ty>
    struct isgreater
    {
        _NODISCARD constexpr auto operator()(const _Ty &lhs, const _Ty &rhs) const
        {
            return std::isgreater(lhs, rhs);
        }
    };

    template <typename _Ty>
    struct greater_equal
    {
        _NODISCARD constexpr auto operator()(const _Ty &lhs, const _Ty &rhs) const
        {
            return lhs >= rhs;
        }
    };

    template <concepts::PieFloating _Ty>
    struct isgreaterequal
    {
        _NODISCARD constexpr auto operator()(const _Ty &lhs, const _Ty &rhs) const
        {
            return std::isgreaterequal(lhs, rhs);
        }
    };

    template <typename _Ty>
    struct less
    {
        _NODISCARD constexpr auto operator()(const _Ty &lhs, const _Ty &rhs) const
        {
            return lhs < rhs;
        }
    };

    template <concepts::PieFloating _Ty>
    struct isless
    {
        _NODISCARD constexpr auto operator()(const _Ty &lhs, const _Ty &rhs) const
        {
            return std::isless(lhs, rhs);
        }
    };

    template <typename _Ty>
    struct less_equal
    {
        _NODISCARD constexpr auto operator()(const _Ty &lhs, const _Ty &rhs) const
        {
            return lhs <= rhs;
        }
    };

    template <concepts::PieFloating _Ty>
    struct islessequal
    {
        _NODISCARD constexpr auto operator()(const _Ty &lhs, const _Ty &rhs) const
        {
            return std::islessequal(lhs, rhs);
        }
    };

    template <concepts::PieArithmetic _Ty>
    struct equal_to
    {
        _NODISCARD constexpr auto operator()(const _Ty &lhs, const _Ty &rhs) const
        {
            if constexpr (concepts::PieIntegral<_Ty>)
            {
                return iequal_to<_Ty>{}(lhs, rhs);
            }
            else if constexpr (concepts::PieFloating<_Ty>)
            {
                return fequal_to<_Ty>{}(lhs, rhs);
            }
        }
    };

    template <concepts::PieArithmetic _Ty>
    struct not_equal_to
    {
        _NODISCARD constexpr auto operator()(const _Ty &lhs, const _Ty &rhs) const
        {
            if constexpr (concepts::PieIntegral<_Ty>)
            {
                return not_iequal_to<_Ty>{}(lhs, rhs);
            }
            else if constexpr (concepts::PieFloating<_Ty>)
            {
                return not_fequal_to<_Ty>{}(lhs, rhs);
            }
        }
    };

    template <concepts::PieIntegral _Ty>
    struct iequal_to
    {
        _NODISCARD constexpr auto operator()(const _Ty &lhs, const _Ty &rhs) const
        {
            return lhs == rhs;
        }
    };

    template <concepts::PieIntegral _Ty>
    struct not_iequal_to
    {
        _NODISCARD constexpr auto operator()(const _Ty &lhs, const _Ty &rhs) const
        {
            return lhs != rhs;
        }
    };

    template <concepts::PieFloating _Ty>
    struct fequal_to
    {
        _NODISCARD constexpr auto operator()(const _Ty &lhs, const _Ty &rhs) const
        {
            return std::abs(lhs - rhs) < std::numeric_limits<_Ty>::epsilon();
        }
    };

    template <concepts::PieFloating _Ty>
    struct not_fequal_to
    {
        _NODISCARD constexpr auto operator()(const _Ty &lhs, const _Ty &rhs) const
        {
            return std::abs(lhs - rhs) > std::numeric_limits<_Ty>::epsilon();
        }
    };

    template <concepts::PieFloating _Ty>
    struct islessgreater
    {
        _NODISCARD constexpr auto operator()(const _Ty &lhs, const _Ty &rhs) const
        {
            return std::islessgreater(lhs, rhs);
        }
    };

    template <concepts::PieFloating _Ty>
    struct isunordered
    {
        _NODISCARD constexpr auto operator()(const _Ty &lhs, const _Ty &rhs) const
        {
            return std::isunordered(lhs, rhs);
        }
    };

#pragma endregion logic

#pragma region bit_wise

    template <typename _Ty>
    struct bitwise_left_shift
    {
        _NODISCARD constexpr auto operator()(const _Ty &lhs, const _Ty &rhs) const
        {
            return lhs << rhs;
        }
    };

    template <>
    struct bitwise_left_shift<void>
    {
        template <class T, class U>
        _NODISCARD constexpr auto operator()(T &&lhs, U &&rhs) const
            -> decltype(std::forward<T>(lhs) << std::forward<U>(rhs))

        {
            return lhs << rhs;
        }
    };

    template <typename _Ty>
    struct bitwise_right_shift
    {
        _NODISCARD constexpr auto operator()(const _Ty &lhs, const _Ty &rhs) const
        {
            return lhs >> rhs;
        }
    };

    template <>
    struct bitwise_right_shift<void>
    {
        template <class T, class U>
        _NODISCARD constexpr auto operator()(T &&lhs, U &&rhs) const
            -> decltype(std::forward<T>(lhs) >> std::forward<U>(rhs))
        {
            return lhs >> rhs;
        }
    };

#pragma endregion

    template <typename _Ty>
    struct logical_xor
    {
        not_iequal_to<_Ty> comp;
        _NODISCARD constexpr bool operator()(const _Ty &lhs, const _Ty &rhs) const
        {
            return comp(lhs, rhs);
        }
    };
#pragma region numeric
#ifdef __cpp_lib_gcd_lcm
    template <typename _Ty>
    struct gcd
    {
        _NODISCARD constexpr auto operator()(const _Ty &lhs, const _Ty &rhs) const
        {
            return std::gcd(lhs, rhs);
        }
    };

    template <typename _Ty>
    struct lcm
    {
        _NODISCARD constexpr auto operator()(const _Ty &lhs, const _Ty &rhs) const
        {
            return std::lcm(lhs, rhs);
        }
    };
#endif
#ifdef __cpp_lib_interpolate
    template <typename _Ty>
    struct midpoint
    {
        _NODISCARD constexpr auto operator()(const _Ty &lhs, const _Ty &rhs) const
        {
            return std::midpoint(lhs, rhs);
        }
    };
#endif

#pragma endregion

    template <typename _Ty>
    struct acc_max_format_str_len
    {
        _NODISCARD constexpr _Ty operator()(const _Ty &lhs, const _Ty &rhs) const
        {
            // #ifdef __cpp_lib_format
            return std::format("{}", lhs).length() < std::format("{}", rhs).length() ? rhs : lhs;
            // #else
            // return std::to_string(lhs).length() < std::to_string(rhs).length() ? rhs : lhs;
            // #endif
        }
    };
} // namespace cpie::mpl::functional::binary

#endif