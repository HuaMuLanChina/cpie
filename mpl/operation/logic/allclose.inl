#include "all.hpp"
#include "bools.hpp"

namespace cpie::mpl::logic
{

    template <typename Tconfig, typename T0, typename T1>
        requires(std::is_same_v<dimension_t<T0>, dimension_t<T1>>)
    _NODISCARD inline constexpr bool allclose(const T0 &v0, const T1 &v1)
    {
        auto x = x_isclose<Tconfig>(v0, v1);
        return all(x);
    };

    template <t_axis AXIS, typename Tconfig, bool keepdims, typename T0, typename T1>
        requires(std::is_same_v<dimension_t<T0>, dimension_t<T1>>)
    _NODISCARD inline constexpr auto allclose(const T0 &v0, const T1 &v1)
    {
        auto x = x_isclose<Tconfig>(v0, v1);
        return all<AXIS, keepdims>(x);
    };

    template <t_axis AXIS, typename Tconfig, bool keepdims, typename T0, typename T1, typename Result>
        requires(std::is_same_v<allclose_result_shape_t<T0, AXIS, keepdims>, dimension_t<Result>> &&
                 std::is_same_v<dimension_t<T0>, dimension_t<T1>>)
    inline constexpr void Allclose(const T0 &v0, const T1 &v1, Result &r)
    {
        auto x = x_isclose<Tconfig>(v0, v1);
        return All<AXIS, keepdims>(x, r);
    };

    template <typename Tconfig, typename T0, typename T1, concepts::PieMask Tmask>
        requires(std::is_same_v<dimension_t<T0>, dimension_t<T1>>)
    _NODISCARD inline constexpr auto allclose_m(const T0 &v0, const T1 &v1, const Tmask &mask)
    {
        auto x = x_isclose<Tconfig>(v0, v1);
        return all_m(x, mask);
    };

    template <t_axis AXIS, typename Tconfig, bool keepdims, typename T0, typename T1, concepts::PieMask Tmask>
        requires(std::is_same_v<dimension_t<T0>, dimension_t<T1>>)
    _NODISCARD inline constexpr auto allclose_m(const T0 &v0, const T1 &v1, const Tmask &mask)
    {
        auto x = x_isclose<Tconfig>(v0, v1);
        return all_m<AXIS, keepdims>(x, mask);
    };

    template <t_axis AXIS, typename Tconfig, bool keepdims, typename T0, typename T1, typename Result, concepts::PieMask Tmask>
        requires(std::is_same_v<allclose_result_shape_t<T0, AXIS, keepdims>, dimension_t<Result>> &&
                 std::is_same_v<dimension_t<T0>, dimension_t<T1>>)
    inline constexpr void Allclose_m(const T0 &v0, const T1 &v1, Result &r, const Tmask &mask)
    {
        auto x = x_isclose<Tconfig>(v0, v1);
        return All_m<AXIS, keepdims>(x, r, mask);
    };
}