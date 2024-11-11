#include "all.hpp"
#include "bools.hpp"

namespace cpie::mpl::logic
{

    template <typename Tconfig, typename T>
    _NODISCARD inline constexpr bool allclose(const T &v0, const T &v1)
    {
        auto x = x_isclose<Tconfig>(v0, v1);
        return all(x);
    };

    template <t_axis AXIS, typename Tconfig, bool keepdims, typename T>
    _NODISCARD inline constexpr auto allclose(const T &v0, const T &v1)
    {
        auto x = x_isclose<Tconfig>(v0, v1);
        return all<AXIS, keepdims>(x);
    };

    template <t_axis AXIS, typename Tconfig, bool keepdims, typename T, typename Result>
        requires(std::is_same_v<allclose_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>>)
    inline constexpr void Allclose(const T &v0, const T &v1, Result &r)
    {
        auto x = x_isclose<Tconfig>(v0, v1);
        return All<AXIS, keepdims>(x, r);
    };

    template <typename Tconfig, typename T, concepts::PieMask Tmask>
    _NODISCARD inline constexpr auto allclose_m(const T &v0, const T &v1, const Tmask &mask)
    {
        auto x = x_isclose<Tconfig>(v0, v1);
        return all_m(x, mask);
    };

    template <t_axis AXIS, typename Tconfig, bool keepdims, typename T, concepts::PieMask Tmask>
    _NODISCARD inline constexpr auto allclose_m(const T &v0, const T &v1, const Tmask &mask)
    {
        auto x = x_isclose<Tconfig>(v0, v1);
        return all_m<AXIS, keepdims>(x, mask);
    };

    template <t_axis AXIS, typename Tconfig, bool keepdims, typename T, typename Result, concepts::PieMask Tmask>
        requires(std::is_same_v<allclose_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>>)
    inline constexpr void Allclose_m(const T &v0, const T &v1, Result &r, const Tmask &mask)
    {
        auto x = x_isclose<Tconfig>(v0, v1);
        return All_m<AXIS, keepdims>(x, r, mask);
    };
}