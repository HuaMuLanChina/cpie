#include "mpl/functional.hpp"

namespace cpie::mpl::alg
{
#pragma region max
    using namespace cpie::mpl::functional;

    template <typename T>
    _NODISCARD inline constexpr auto max(const T &v)
    {
        return accumulate<binary::max>(v);
    }

    template <typename T>
    _NODISCARD inline constexpr auto max(const T &v, value_type_t<T> initial)
    {
        return accumulate<binary::max>(v, initial);
    }

    //---------------------------------------------------------------------------------------------

    template <t_axis  AXIS, bool keepdims, typename T>
    _NODISCARD inline constexpr auto max(const T &v)
    {
        return accumulate<AXIS, binary::max, keepdims>(v);
    };

    template <t_axis  AXIS, bool keepdims, typename T, typename I>
    _NODISCARD inline constexpr auto max(const T &v, const I &initial)
    {
        return accumulate<AXIS, binary::max, keepdims>(v, initial);
    }

    //---------------------------------------------------------------------------------------------

    template <t_axis  AXIS, bool keepdims, typename T, typename Result>
        requires(std::is_same_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>>)
    inline constexpr void Max(const T &v, Result &r)
    {
        return Accumulate<AXIS, binary::max, keepdims>(v, r);
    }

    template <t_axis  AXIS, bool keepdims, typename T, typename Result, typename I>
        requires(std::is_same_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>>)
    inline constexpr void Max(const T &v, Result &r, const I &initial)
    {
        return Accumulate<AXIS, binary::max, keepdims>(v, r, initial);
    }

    //---------------------------------------------------------------------------------------------

    template <typename T, concepts::PieMask Tmask>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    _NODISCARD inline constexpr auto max_m(const T &v, const Tmask &mask)
    {
        return accumulate_m<binary::max>(v, mask);
    }

    template <typename T, concepts::PieMask Tmask>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    _NODISCARD inline constexpr auto max_m(const T &v, const Tmask &mask, value_type_t<T> initial)
    {
        return accumulate_m<binary::max>(v, mask, initial);
    }

    //---------------------------------------------------------------------------------------------

    template <t_axis  AXIS, bool keepdims , typename T, concepts::PieMask Tmask>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    _NODISCARD inline constexpr auto max_m(const T &v, const Tmask &mask)
    {
        return accumulate_m<AXIS, binary::max, keepdims>(v, mask);
    }

    template <t_axis  AXIS, bool keepdims, typename T, concepts::PieMask Tmask, typename I>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    _NODISCARD inline constexpr auto max_m(const T &v, const Tmask &mask, const I &initial)
    {
        return accumulate_m<AXIS, binary::max, keepdims>(v, mask, initial);
    }

    //---------------------------------------------------------------------------------------------

    template <t_axis  AXIS, bool keepdims , typename T, typename Result, concepts::PieMask Tmask>
        requires(std::is_same_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    inline constexpr void Max_m(const T &v, Result &r, const Tmask &mask)
    {
        return Accumulate_m<AXIS, binary::max, keepdims>(v, r, mask);
    }

    template <t_axis  AXIS, bool keepdims, typename T, typename Result, concepts::PieMask Tmask, typename I>
        requires(std::is_same_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    inline constexpr void Max_m(const T &v, Result &r, const Tmask &mask, const I &initial)
    {
        return Accumulate_m<AXIS, binary::max, keepdims>(v, r, mask, initial);
    }
#pragma endregion // max
} // namespace cpie::mpl::alg