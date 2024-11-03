#ifndef PIE_GEOMETRY_MPL_MATH_TENSOR_FUNCTIONAL_OP_HPP
#define PIE_GEOMETRY_MPL_MATH_TENSOR_FUNCTIONAL_OP_HPP

#include <format>
#include <cmath>

namespace cpie::mpl::functional::binary
{
    template <typename _Ty, template <typename> class _Tbinary>
    struct flip
    {
        _Tbinary<_Ty> binary;
        _NODISCARD constexpr _Ty operator()(const _Ty &_Left, const _Ty &_Right) const
        {
            return binary(_Right, _Left);
        }
    };

    template <typename _Ty>
    struct pick_1st
    {
        _NODISCARD constexpr _Ty operator()(const _Ty &_Left, const _Ty &_Right) const
        {
            return _Left;
        }
    };

    template <typename _Ty>
    struct pick_2nd
    {
        _NODISCARD constexpr _Ty operator()(const _Ty &_Left, const _Ty &_Right) const
        {
            return _Right;
        }
    };

    template <typename _Ty>
    struct max
    {
        _NODISCARD constexpr _Ty operator()(const _Ty &_Left, const _Ty &_Right) const
        {
            return _Left > _Right ? _Left : _Right;
        }
    };

    template <typename _Ty>
    struct min
    {
        _NODISCARD constexpr _Ty operator()(const _Ty &_Left, const _Ty &_Right) const
        {
            return _Left > _Right ? _Right : _Left;
        }
    };

    template <typename _Ty>
    struct power
    {
        _NODISCARD constexpr bool operator()(const _Ty &_Left, const _Ty &_Right) const
        {
            return std::pow(_Left, _Right);
        }
    };

#pragma region logic
    template <typename _Ty>
    struct is_great_than
    {
        _NODISCARD constexpr bool operator()(const _Ty &_Left, const _Ty &_Right) const
        {
            return _Left > _Right;
        }
    };

    template <typename _Ty>
    struct is_gteq_than
    {
        _NODISCARD constexpr bool operator()(const _Ty &_Left, const _Ty &_Right) const
        {
            return _Left >= _Right;
        }
    };

    template <typename _Ty>
    struct is_less_than
    {
        _NODISCARD constexpr bool operator()(const _Ty &_Left, const _Ty &_Right) const
        {
            return _Left < _Right;
        }
    };

    template <typename _Ty>
    struct is_lesseq_than
    {
        _NODISCARD constexpr bool operator()(const _Ty &_Left, const _Ty &_Right) const
        {
            return _Left <= _Right;
        }
    };

    template <concepts::PieArithmetic _Ty>
    struct is_equal_than
    {
        _NODISCARD constexpr bool operator()(const _Ty &_Left, const _Ty &_Right) const
        {
            if constexpr (concepts::PieIntegral<_Ty>)
            {
                return is_iequal_than<_Ty>{}(_Left, _Right);
            }
            else if constexpr (concepts::PieIntegral<_Ty>)
            {
                return is_fequal_than<_Ty>{}(_Left, _Right);
            }
        }
    };

    template <concepts::PieIntegral _Ty>
    struct is_iequal_than
    {
        _NODISCARD constexpr bool operator()(const _Ty &_Left, const _Ty &_Right) const
        {
            return _Left == _Right;
        }
    };

    template <concepts::PieFloating _Ty>
    struct is_fequal_than
    {
        _NODISCARD constexpr bool operator()(const _Ty &_Left, const _Ty &_Right) const
        {
            return std::abs(_Left - _Right) < std::numeric_limits<_Ty>::epsilon;
        }
    };

#pragma endregion logic

    template <typename _Ty>
    struct acc_max_format_str_len
    {
        _NODISCARD constexpr _Ty operator()(const _Ty &_Left, const _Ty &_Right) const
        {
            return std::format("{}", _Left).length() < std::format("{}", _Right).length() ? _Right : _Left;
        }
    };
} // namespace cpie::mpl::functional::binary

#endif