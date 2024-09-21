#ifndef PIE_GEOMETRY_MPL_MATH_TENSOR_FUNCTIONAL_OP_HPP
#define PIE_GEOMETRY_MPL_MATH_TENSOR_FUNCTIONAL_OP_HPP

#ifdef MSVC_ONLY
#include <format>
#endif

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
                struct acc_max_format_str_len
                {
                    _NODISCARD constexpr _Ty operator()(const _Ty &_Left, const _Ty &_Right) const
                    {
#ifdef MSVC_ONLY
                        return std::format("{}", _Left).length() < std::format("{}", _Right).length() ? _Right : _Left;
#else
                        return std::to_string(_Left).length() < std::to_string(_Right).length() ? _Right : _Left;
#endif // MSVC_ONLY
                    }
                };
            } // namespace binary
        } // namespace func_op
    } // namespace mpl
} // namespacegeo

#endif