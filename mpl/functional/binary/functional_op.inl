#ifndef PIE_GEOMETRY_MPL_MATH_TENSOR_FUNCTIONAL_OP_HPP
#define PIE_GEOMETRY_MPL_MATH_TENSOR_FUNCTIONAL_OP_HPP

#include <format>

namespace cpie
{
    namespace mpl
    {
        namespace functional
        {
            namespace binary
            {
                template <typename _Ty>
                struct assign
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
                struct acc_max_format_str_len
                {
                    _NODISCARD constexpr _Ty operator()(const _Ty &_Left, const _Ty &_Right) const
                    {
                        return std::format("{}", _Left).length() < std::format("{}", _Right).length() ? _Right : _Left;
                    }
                };
            } // namespace binary
        } // namespace func_op
    } // namespace mpl
} // namespacegeo

#endif