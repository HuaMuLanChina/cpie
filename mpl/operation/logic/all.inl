#include "mpl/virtual_primary_template.hpp"
#include "mpl/algorithm/accumulate.hpp"
#include "mpl/core/shape.hpp"

namespace cpie::mpl::logic
{
#pragma region all
    template <typename T>
    _NODISCARD inline constexpr bool all(const T &v)
    {
        return alg::accumulate<std::logical_and>(v, true);
    }

    template <t_axis AXIS, bool keepdims, typename T>
    _NODISCARD inline constexpr auto all(const T &v)
    {
        return alg::accumulate<AXIS, std::logical_and, keepdims>(v, true);
    };

    template <t_axis AXIS, bool keepdims, typename T, typename Result>
        requires(std::is_same_v<all_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>>)
    inline constexpr void All(const T &v, Result &r)
    {
        alg::Accumulate<AXIS, std::logical_and, keepdims>(v, r, true);
    };

    template <typename T, concepts::PieMask Tmask>
    _NODISCARD inline constexpr auto all_m(const T &v, const Tmask &mask)
    {
        return alg::accumulate_m<std::logical_and>(v, mask, true);
    }

    template <t_axis AXIS, bool keepdims, typename T, concepts::PieMask Tmask>
    _NODISCARD inline constexpr auto all_m(const T &v, const Tmask &mask)
    {
        return alg::accumulate_m<AXIS, std::logical_and, keepdims>(v, mask, true);
    }

    template <t_axis AXIS, bool keepdims, typename T, typename Result, concepts::PieMask Tmask>
        requires(std::is_same_v<all_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>>)
    inline constexpr void All_m(const T &v, Result &r, const Tmask &mask)
    {
        return alg::Accumulate_m<AXIS, std::logical_and, keepdims>(v, r, mask, true);
    }
#pragma endregion // all
} // namespace cpie::mpl::logic