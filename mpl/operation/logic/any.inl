#include "mpl/virtual_primary_template.hpp"
#include "mpl/algorithm/accumulate.hpp"
#include "mpl/core/shape.hpp"

namespace cpie::mpl::logic
{
    template <typename T>
    inline constexpr bool any(const T &v)
    {
        return alg::accumulate<std::logical_or>(v, false);
    };

    template <t_axis AXIS, bool keepdims, typename T>
    _NODISCARD inline constexpr auto any(const T &v)
    {
        return alg::accumulate<AXIS, std::logical_or, keepdims>(v, false);
    };

    template <t_axis AXIS, bool keepdims, typename T, typename Result>
        requires(std::is_same_v<any_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>>)
    inline constexpr void Any(const T &v, Result &r)
    {
        alg::Accumulate<AXIS, std::logical_or, keepdims>(v, r, false);
    };

    template <typename T, concepts::PieMask Tmask>
    _NODISCARD inline constexpr auto any_m(const T &v, const Tmask &mask)
    {
        return alg::accumulate_m<std::logical_or>(v, mask, false);
    }

    template <t_axis AXIS, bool keepdims, typename T, concepts::PieMask Tmask>
    _NODISCARD inline constexpr auto any_m(const T &v, const Tmask &mask)
    {
        return alg::accumulate_m<AXIS, std::logical_or, keepdims>(v, mask, false);
    }

    template <t_axis AXIS, bool keepdims, typename T, typename Result, concepts::PieMask Tmask>
        requires(std::is_same_v<any_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>>)
    inline constexpr void Any_m(const T &v, Result &r, const Tmask &mask)
    {
        return alg::Accumulate_m<AXIS, std::logical_or, keepdims>(v, r, mask, false);
    }
}