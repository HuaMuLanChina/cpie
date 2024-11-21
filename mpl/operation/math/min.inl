#include "mpl/virtual_primary_template.hpp"
#include "mpl/core/shape.hpp"
#include "mpl/algorithm/accumulate.hpp"
#include "mpl/functional.hpp"

namespace cpie::mpl::math
{
#pragma region min
    using namespace cpie::mpl::functional;

    template <typename T>
    _NODISCARD inline constexpr auto min(const T &v)
    {
        return alg::accumulate<binary::min>(v);
    }

    template <typename T>
    _NODISCARD inline constexpr auto min(const T &v, value_type_t<T> initial)
    {
        return alg::accumulate<binary::min>(v, initial);
    }

    //---------------------------------------------------------------------------------------------

    template <t_axis AXIS, bool keepdims, typename T>
    _NODISCARD inline constexpr auto min(const T &v)
    {
        return alg::accumulate<AXIS, binary::min, keepdims>(v);
    }

    template <t_axis AXIS, bool keepdims, typename T, typename I>
    _NODISCARD inline constexpr auto min(const T &v, const I &initial)
    {
        return alg::accumulate<AXIS, binary::min, keepdims>(v, initial);
    }

    //---------------------------------------------------------------------------------------------

    template <t_axis AXIS, bool keepdims, typename T, typename Result>
        requires(std::is_same_v<min_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>>)
    inline constexpr void Min(const T &v, Result &r)
    {
        return alg::Accumulate<AXIS, binary::min, keepdims>(v, r);
    }

    template <t_axis AXIS, bool keepdims, typename T, typename Result, typename I>
        requires(std::is_same_v<min_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>>)
    inline constexpr void Min(const T &v, Result &r, const I &initial)
    {
        return alg::Accumulate<AXIS, binary::min, keepdims>(v, r, initial);
    }

    //---------------------------------------------------------------------------------------------

    template <typename T, concepts::PieMask Tmask>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    _NODISCARD inline constexpr auto min_m(const T &v, const Tmask &mask)
    {
        return alg::accumulate_m<binary::min>(v, mask);
    }

    template <typename T, concepts::PieMask Tmask>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    _NODISCARD inline constexpr auto min_m(const T &v, const Tmask &mask, value_type_t<T> initial)
    {
        return alg::accumulate_m<binary::min>(v, mask, initial);
    }

    //---------------------------------------------------------------------------------------------

    template <t_axis AXIS, bool keepdims, typename T, concepts::PieMask Tmask>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    _NODISCARD inline constexpr auto min_m(const T &v, const Tmask &mask)
    {
        return alg::accumulate_m<AXIS, binary::min, keepdims>(v, mask);
    }

    template <t_axis AXIS, bool keepdims, typename T, concepts::PieMask Tmask, typename I>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    _NODISCARD inline constexpr auto min_m(const T &v, const Tmask &mask, const I &initial)
    {
        return alg::accumulate_m<AXIS, binary::min, keepdims>(v, mask, initial);
    }

    //---------------------------------------------------------------------------------------------

    template <t_axis AXIS, bool keepdims, typename T, typename Result, concepts::PieMask Tmask>
        requires(std::is_same_v<min_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    inline constexpr void Min_m(const T &v, Result &r, const Tmask &mask)
    {
        return alg::Accumulate_m<AXIS, binary::min, keepdims>(v, r, mask);
    }

    template <t_axis AXIS, bool keepdims, typename T, typename Result, concepts::PieMask Tmask, typename I>
        requires(std::is_same_v<min_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    inline constexpr void Min_m(const T &v, Result &r, const Tmask &mask, const I &initial)
    {
        return alg::Accumulate_m<AXIS, binary::min, keepdims>(v, r, mask, initial);
    }
#pragma endregion // min
} // namespace cpie::mpl::math