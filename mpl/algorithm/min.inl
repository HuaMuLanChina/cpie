#include "mpl/functional.hpp"

namespace cpie::mpl::alg
{
#pragma region min
    using namespace cpie::mpl::functional;

    template <typename T>
    _NODISCARD inline constexpr auto min(const T &v)
    {
        return accumulate<binary::min>(v);
    }

    template <typename T>
    _NODISCARD inline constexpr auto min(const T &v, value_type_t<T> initial)
    {
        return accumulate<binary::min>(v, initial);
    }

    //---------------------------------------------------------------------------------------------

    template <size_t axis, bool keepdims , typename T>
    _NODISCARD inline constexpr auto min(const T &v)
    {
        return accumulate<axis, binary::min, keepdims>(v);
    }

    template <size_t axis, bool keepdims, typename T, typename I>
    _NODISCARD inline constexpr auto min(const T &v, const I &initial)
    {
        return accumulate<axis, binary::min, keepdims>(v, initial);
    }

    //---------------------------------------------------------------------------------------------

    template <size_t axis, bool keepdims , typename T, typename Result>
        requires(std::is_same_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<Result>>)
    inline constexpr void Min(const T &v, Result &r)
    {
        return Accumulate<axis, binary::min, keepdims>(v, r);
    }

    template <size_t axis, bool keepdims, typename T, typename Result, typename I>
        requires(std::is_same_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<Result>>)
    inline constexpr void Min(const T &v, Result &r, const I &initial)
    {
        return Accumulate<axis, binary::min, keepdims>(v, r, initial);
    }

    //---------------------------------------------------------------------------------------------

    template <typename T, concepts::PieMask Tmask>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    _NODISCARD inline constexpr auto min_m(const T &v, const Tmask &mask)
    {
        return accumulate_m<binary::min>(v, mask);
    }

    template <typename T, concepts::PieMask Tmask>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    _NODISCARD inline constexpr auto min_m(const T &v, const Tmask &mask, value_type_t<T> initial)
    {
        return accumulate_m<binary::min>(v, mask, initial);
    }

    //---------------------------------------------------------------------------------------------

    template <size_t axis, bool keepdims , typename T, concepts::PieMask Tmask>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    _NODISCARD inline constexpr auto min_m(const T &v, const Tmask &mask)
    {
        return accumulate_m<axis, binary::min, keepdims>(v, mask);
    }

    template <size_t axis, bool keepdims, typename T, concepts::PieMask Tmask, typename I>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    _NODISCARD inline constexpr auto min_m(const T &v, const Tmask &mask, const I &initial)
    {
        return accumulate_m<axis, binary::min, keepdims>(v, mask, initial);
    }

    //---------------------------------------------------------------------------------------------

    template <size_t axis, bool keepdims , typename T, typename Result, concepts::PieMask Tmask>
        requires(std::is_same_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<Result>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    inline constexpr void Min_m(const T &v, Result &r, const Tmask &mask)
    {
        return Accumulate_m<axis, binary::min, keepdims>(v, r, mask);
    }

    template <size_t axis, bool keepdims, typename T, typename Result, concepts::PieMask Tmask, typename I>
        requires(std::is_same_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<Result>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    inline constexpr void Min_m(const T &v, Result &r, const Tmask &mask, const I &initial)
    {
        return Accumulate_m<axis, binary::min, keepdims>(v, r, mask, initial);
    }
#pragma endregion // min
} // namespace cpie::mpl::alg