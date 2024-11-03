#include "all.hpp"
namespace cpie::mpl::logic
{
    namespace details
    {
        template <typename Tconfig, typename _Ty>
        struct _allclostT;

        template <double rtol, double atol, typename _Ty>
        struct _allclostT<allclose_config<rtol, atol, false>, _Ty>
        {
            // absolute(a - b) <= (atol + rtol * absolute(b))
            _NODISCARD constexpr bool operator()(const _Ty &_Left, const _Ty &_Right) const
            {
                return std::abs(_Left - _Right) < (atol + rtol * std::abs(_Right))
            }
        };

        template <double rtol, double atol, typename _Ty>
        struct _allclostT<allclose_config<rtol, atol, true>, _Ty>
        {
            // absolute(a - b) <= (atol + rtol * absolute(b)) and NaN == NaN return true
            _NODISCARD constexpr bool operator()(const _Ty &_Left, const _Ty &_Right) const
            {
                if (std::isnan(_Left) && std::isnan(_Right))
                    return true;
                return std::abs(_Left - _Right) < (atol + rtol * std::abs(_Right))
            }
        };
    } // namespace details

    template <typename Tconfig, typename T>
    _NODISCARD inline constexpr bool allclose(const T &v0, const T &v1)
    {
        auto x = x_binary(v0, v1, details::_allclostT<Tconfig, value_type_t<T>>{});
        return all(x);
    };

    template <t_axis AXIS, typename Tconfig, bool keepdims, typename T>
    _NODISCARD inline constexpr auto allclose(const T &v0, const T &v1)
    {
        auto x = x_binary(v0, v1, details::_allclostT<Tconfig, value_type_t<T>>{});
        return all<AXIS, keepdims>(x);
    };

    template <t_axis AXIS, typename Tconfig, bool keepdims, typename T, typename Result>
        requires(std::is_same_v<allclose_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>>)
    inline constexpr void Allclose(const T &v0, const T &v1, Result &r)
    {
        auto x = x_binary(v0, v1, details::_allclostT<Tconfig, value_type_t<T>>{});
        return All<AXIS, keepdims>(x, r);
    };

    template <typename Tconfig, typename T, concepts::PieMask Tmask>
    _NODISCARD inline constexpr auto allclose_m(const T &v0, const T &v1, const Tmask &mask)
    {
        auto x = x_binary(v0, v1, details::_allclostT<Tconfig, value_type_t<T>>{});
        return allclose_m(x, Tmask);
    };

    template <t_axis AXIS, typename Tconfig, bool keepdims, typename T, concepts::PieMask Tmask>
    _NODISCARD inline constexpr auto allclose_m(const T &v0, const T &v1, const Tmask &mask)
    {
        auto x = x_binary(v0, v1, details::_allclostT<Tconfig, value_type_t<T>>{});
        return allclose_m<AXIS, keepdims>(x, Tmask);
    };

    template <t_axis AXIS, typename Tconfig, bool keepdims, typename T, typename Result, concepts::PieMask Tmask>
        requires(std::is_same_v<allclose_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>>)
    inline constexpr void Allclose_m(const T &v0, const T &v1, Result &r, const Tmask &mask)
    {
        auto x = x_binary(v0, v1, details::_allclostT<Tconfig, value_type_t<T>>{});
        return allclose_m<AXIS, keepdims>(x, r, Tmask);
    };
}