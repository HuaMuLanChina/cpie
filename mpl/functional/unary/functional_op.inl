#include <numbers>
namespace cpie::functional::unary
{
    template <typename _Ty>
    struct abs
    {
        _NODISCARD constexpr auto operator()(const _Ty &_Oprand) const
        {
            return std::abs(_Oprand);
        }
    };

    template <typename _Ty>
    struct fpclassify
    {
        _NODISCARD constexpr auto operator()(const _Ty &_Oprand) const
        {
            return std::fpclassify(_Oprand);
        }
    };

    template <typename _Ty>
    struct isfinite
    {
        _NODISCARD constexpr auto operator()(const _Ty &_Oprand) const
        {
            return std::isfinite(_Oprand);
        }
    };

    template <typename _Ty>
    struct isinf
    {
        _NODISCARD constexpr auto operator()(const _Ty &_Oprand) const
        {
            return std::isinf(_Oprand);
        }
    };

    template <typename _Ty>
    struct isnan
    {
        _NODISCARD constexpr auto operator()(const _Ty &_Oprand) const
        {
            return std::isnan(_Oprand);
        }
    };

    template <typename _Ty>
    struct isnormal
    {
        _NODISCARD constexpr auto operator()(const _Ty &_Oprand) const
        {
            return std::isnormal(_Oprand);
        }
    };

    template <typename _Ty>
    struct signbit
    {
        _NODISCARD constexpr auto operator()(const _Ty &_Oprand) const
        {
            return std::signbit(_Oprand);
        }
    };

    template <typename _Ty>
    struct deg2rad
    {
        // x * pi / 180
        _NODISCARD constexpr auto operator()(const _Ty &_Oprand) const
        {
            if constexpr (concepts::PieSinglePre<_Ty>)
            {
                return _Oprand * std::numbers::pi_v<float> / 180;
            }
            else
            {
                return _Oprand * std::numbers::pi_v<_Ty> / 180;
            }
        }
    };

    template <typename _Ty>
    struct rad2deg
    {
        // 180 * x / pi
        _NODISCARD constexpr auto operator()(const _Ty &_Oprand) const
        {
            if constexpr (concepts::PieSinglePre<_Ty>)
            {
                return 180 * _Oprand / std::numbers::pi_v<float>;
            }
            else
            {
                return 180 * _Oprand / std::numbers::pi_v<_Ty>;
            }
        }
    };

    template <typename _Ty>
    struct reciprocal
    {
        _NODISCARD constexpr auto operator()(const _Ty &_Oprand) const
        {
            return 1 / _Oprand;
        }
    };

    template <typename _Ty>
    struct sign
    {
        _NODISCARD constexpr auto operator()(const _Ty &_Oprand) const
        {
            return _Oprand == 0 ? 0 : (_Oprand < 0 ? -1 : 1);
        }
    };
}
