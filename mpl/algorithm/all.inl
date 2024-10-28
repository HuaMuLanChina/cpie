namespace cpie::mpl::alg
{
#pragma region all
    template <typename T>
    _NODISCARD inline constexpr bool all(const T &v)
    {
        return accumulate<std::logical_and>(v, true);
    }

    template <size_t axis, bool keepdims, typename T>
    _NODISCARD inline constexpr auto all(const T &v)
    {
        return accumulate<axis, std::logical_and, keepdims>(v, true);
    };

    template <size_t axis, bool keepdims, typename T, typename Result>
        requires(std::is_same_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<Result>>)
    inline constexpr void All(const T &v, Result &r)
    {
        Accumulate<axis, std::logical_and, keepdims>(v, r, true);
    };

    template <typename T, concepts::PieMask Tmask>
    _NODISCARD inline constexpr auto all_m(const T &v, const Tmask &mask)
    {
        return accumulate_m<std::logical_and>(v, mask, true);
    }

    template <size_t axis, bool keepdims, typename T, concepts::PieMask Tmask>
    _NODISCARD inline constexpr auto all_m(const T &v, const Tmask &mask)
    {
        return accumulate_m<axis, std::logical_and, keepdims>(v, mask, true);
    }

    template <size_t axis, bool keepdims, typename T, typename Result, concepts::PieMask Tmask>
        requires(std::is_same_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<Result>>)
    inline constexpr void All_m(const T &v, Result &r, const Tmask &mask)
    {
        return Accumulate_m<axis, std::logical_and, keepdims>(v, r, mask, true);
    }
#pragma endregion // all
} // namespace cpie::mpl::alg