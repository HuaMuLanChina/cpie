namespace cpie::mpl::alg
{
#pragma region sum
    template <typename T>
    _NODISCARD inline constexpr auto sum(const T &v, value_type_t<T> initial)
    {
        return accumulate<std::plus>(v, initial);
    }

    template <size_t axis, bool keepdims, typename T, typename I>
    _NODISCARD inline constexpr auto sum(const T &v, const I &initial)
    {
        return accumulate<axis, std::plus, keepdims>(v, initial);
    }

    template <size_t axis, bool keepdims, typename T, typename Result, typename I>
        requires(std::is_same_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<Result>>)
    inline constexpr void Sum(const T &v, Result &r, const I &initial)
    {
        return Accumulate<axis, std::plus, keepdims>(v, r, initial);
    }

    template <typename T, concepts::PieMask Tmask>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    _NODISCARD inline constexpr auto sum_m(const T &v, const Tmask &mask, value_type_t<T> initial)
    {
        return accumulate_m<std::plus>(v, mask, initial);
    }

    template <size_t axis, bool keepdims, typename T, concepts::PieMask Tmask, typename I>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    _NODISCARD inline constexpr auto sum_m(const T &v, const Tmask &mask, const I &initial)
    {
        return accumulate_m<axis, std::plus, keepdims>(v, mask, initial);
    }

    template <size_t axis, bool keepdims, typename T, typename Result, concepts::PieMask Tmask, typename I>
        requires(std::is_same_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<Result>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    inline constexpr void Sum_m(const T &v, Result &r, const Tmask &mask, const I &initial)
    {
        return Accumulate_m<axis, std::plus, keepdims>(v, r, mask, initial);
    }
#pragma endregion // sum
} // namespace cpie::mpl::alg