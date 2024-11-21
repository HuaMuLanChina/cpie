#include "mpl/virtual_primary_template.hpp"
#include "mpl/core/shape.hpp"
#include "mpl/algorithm/accumulate.hpp"

namespace cpie::mpl::math
{
#pragma region sum
    template <typename T>
    _NODISCARD inline constexpr auto sum(const T &v, value_type_t<T> initial)
    {
        return alg::accumulate<std::plus>(v, initial);
    }

    template <t_axis AXIS, bool keepdims, typename T, typename I>
    _NODISCARD inline constexpr auto sum(const T &v, const I &initial)
    {
        return alg::accumulate<AXIS, std::plus, keepdims>(v, initial);
    }

    template <t_axis AXIS, bool keepdims, typename T, typename Result, typename I>
        requires(std::is_same_v<sum_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>>)
    inline constexpr void Sum(const T &v, Result &r, const I &initial)
    {
        return alg::Accumulate<AXIS, std::plus, keepdims>(v, r, initial);
    }

    template <typename T, concepts::PieMask Tmask>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    _NODISCARD inline constexpr auto sum_m(const T &v, const Tmask &mask, value_type_t<T> initial)
    {
        return alg::accumulate_m<std::plus>(v, mask, initial);
    }

    template <t_axis AXIS, bool keepdims, typename T, concepts::PieMask Tmask, typename I>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    _NODISCARD inline constexpr auto sum_m(const T &v, const Tmask &mask, const I &initial)
    {
        return alg::accumulate_m<AXIS, std::plus, keepdims>(v, mask, initial);
    }

    template <t_axis AXIS, bool keepdims, typename T, typename Result, concepts::PieMask Tmask, typename I>
        requires(std::is_same_v<sum_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    inline constexpr void Sum_m(const T &v, Result &r, const Tmask &mask, const I &initial)
    {
        return alg::Accumulate_m<AXIS, std::plus, keepdims>(v, r, mask, initial);
    }
#pragma endregion // sum
} // namespace cpie::mpl::math