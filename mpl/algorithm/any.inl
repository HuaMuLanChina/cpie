namespace cpie::mpl::alg
{
    template <typename T>
    inline constexpr bool any(const T &v)
    {
        return accumulate<std::logical_or>(v, false);
    };

    template <t_axis AXIS, bool keepdims, typename T>
    _NODISCARD inline constexpr auto any(const T &v)
    {
        return accumulate<AXIS, std::logical_or, keepdims>(v, false);
    };

    template <t_axis AXIS, bool keepdims, typename T, typename Result>
        requires(std::is_same_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>>)
    inline constexpr void Any(const T &v, Result &r)
    {
        Accumulate<AXIS, std::logical_or, keepdims>(v, r, false);
    };

    template <typename T, concepts::PieMask Tmask>
    _NODISCARD inline constexpr auto any_m(const T &v, const Tmask &mask)
    {
        return accumulate_m<std::logical_or>(v, mask, false);
    }

    template <t_axis AXIS, bool keepdims, typename T, concepts::PieMask Tmask>
    _NODISCARD inline constexpr auto any_m(const T &v, const Tmask &mask)
    {
        return accumulate_m<AXIS, std::logical_or, keepdims>(v, mask, false);
    }

    template <t_axis AXIS, bool keepdims, typename T, typename Result, concepts::PieMask Tmask>
        requires(std::is_same_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>>)
    inline constexpr void Any_m(const T &v, Result &r, const Tmask &mask)
    {
        return Accumulate_m<AXIS, std::logical_or, keepdims>(v, r, mask, false);
    }
}