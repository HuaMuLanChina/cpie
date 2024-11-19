namespace cpie::mpl::alg
{
    namespace details
    {
        template <typename T, concepts::PieMask Tmask, typename BinaryOpF, t_dimension Idx>
        struct accumulate_with_initialT
        {
            using shape = dimension_t<T>;
            using mask_shape = dimension_t<Tmask>;
            using sel = shape_idx::map_linear_2_select_t<shape, Idx>;
            using msel = shape_idx::broadcasting_correspondence_t<mask_shape, shape, sel>;

            inline static constexpr auto result(const T &v, BinaryOpF op, const Tmask &mask, const value_type_t<T> &initial)
            {
                return _get<msel>(mask) ? op(_get<Idx>(v), accumulate_with_initialT<T, Tmask, BinaryOpF, Idx - 1>::result(v, op, mask, initial)) : accumulate_with_initialT<T, Tmask, BinaryOpF, Idx - 1>::result(v, op, mask, initial);
            }

            inline static constexpr auto result(const T &v, BinaryOpF op, const value_type_t<T> &initial)
            {
                return op(_get<Idx>(v), accumulate_with_initialT<T, Tmask, BinaryOpF, Idx - 1>::result(v, op, initial));
            }
        };

        template <typename T, concepts::PieMask Tmask, typename BinaryOpF>
        struct accumulate_with_initialT<T, Tmask, BinaryOpF, 0>
        {

            inline static constexpr auto result(const T &v, BinaryOpF op, const Tmask &mask, const value_type_t<T> &initial)
            {
                return _get<0>(mask) ? op(_get<0>(v), initial) : initial;
            }

            inline static constexpr auto result(const T &v, BinaryOpF op, const value_type_t<T> &initial)
            {
                return op(_get<0>(v), initial);
            }
        };

        template <typename T, typename I, typename R, concepts::PieMask Tmask, typename BinaryOp, t_normalized_axis R_AXIS>
        struct accumulate_axis_with_initialT
        {
            using shape = dimension_t<T>;
            using result_shape = dimension_t<R>;
            using for_shape = shape_idx::nfront_t<shape, R_AXIS>;
            inline static constexpr void apply(const T &v, const Tmask &mask, R &r, BinaryOp bop, const I &initial)
            {
                inplace_shape_broadcasting_op<functional::binary::pick_2nd>(r, initial);
                if constexpr (std::is_same_v<Tmask, bool>)
                {
                    if (mask)
                        _apply(v, r, bop);
                }
                else
                {
                    _apply(v, mask, r, bop);
                }
            }

            inline static constexpr void _apply(const T &v, const Tmask &mask, R &r, BinaryOp bop)
            {
                utls::for_shape_i<for_shape>(
                    [&](auto... i)
                    {
                        using mask_shape = dimension_t<Tmask>;
                        using mapping_shape = shape_idx::pop_nback_t<shape, shape::size() - sizeof...(i)>;
                        using padding_mask_shape = typename std::conditional_t<(shape::size() > mask_shape::size()), shape_idx::details::alignr_paddingT<shape, mask_shape>, dimension<Tmask>>::type;
                        using mapping_mask_shape = shape_idx::pop_nback_t<padding_mask_shape, shape::size() - sizeof...(i)>;
                        using mask_select = shape_idx::broadcasting_correspondence_t<mapping_mask_shape, mapping_shape, shape_idx::select<i...>>;
                        auto subi = x_sub<i...>(v);
                        auto subi_r = v_sub<i...>(r);
                        auto padding_mask = x_reshape<padding_mask_shape>(mask);
                        auto subi_m = x_sub<mask_select>(padding_mask);
                        accumulate_axis_with_initialT<decltype(subi), I, decltype(subi_r), decltype(subi_m), BinaryOp, 0>::_apply(subi, subi_m, subi_r, bop);
                    });
            }

            inline static constexpr void _apply(const T &v, R &r, BinaryOp bop)
            {
                utls::for_shape_i<for_shape>(
                    [&](auto... i)
                    {
                        auto subi = x_sub<i...>(v);
                        auto subi_r = v_sub<i...>(r);
                        accumulate_axis_with_initialT<decltype(subi), I, decltype(subi_r), Tmask, BinaryOp, 0>::_apply(subi, subi_r, bop);
                    });
            }
        };

        template <typename T, typename I, typename R, concepts::PieMask Tmask, typename BinaryOp>
        struct accumulate_axis_with_initialT<T, I, R, Tmask, BinaryOp, 0>
        {
            using shape = dimension_t<T>;
            using result_shape = dimension_t<R>;
            inline static constexpr void apply(const T &v, const Tmask &mask, R &r, BinaryOp bop, const I &initial)
            {
                inplace_shape_broadcasting_op<functional::binary::pick_2nd>(r, initial);
                if constexpr (std::is_same_v<Tmask, bool>)
                {
                    if (mask)
                        _apply(v, r, bop);
                }
                else
                {
                    _apply(v, mask, r, bop);
                }
            }

            inline static constexpr void _apply(const T &v, const Tmask &mask, R &r, BinaryOp bop)
            {
                utls::for_range_i<shape_idx::front_t<shape>::value>(
                    [&](auto j)
                    {
                        using mapping_shape = shape_idx::pop_nback_t<shape, shape::size() - 1>;
                        using mask_shape = dimension_t<Tmask>;
                        using padding_mask_shape = typename std::conditional_t<(shape::size() > mask_shape::size()), shape_idx::details::alignr_paddingT<shape, mask_shape>, dimension<Tmask>>::type;
                        using mapping_mask_shape = shape_idx::pop_nback_t<padding_mask_shape, shape::size() - 1>;
                        using mask_select = shape_idx::broadcasting_correspondence_t<mapping_mask_shape, mapping_shape, shape_idx::select<j>>;
                        auto subj = x_sub<j>(v);
                        auto padding_mask = x_reshape<padding_mask_shape>(mask);
                        auto subj_mask = x_sub<mask_select>(padding_mask);
                        inplace_element_wise_mop(r, subj, subj_mask, bop);
                    });
            }

            inline static constexpr void _apply(const T &v, R &r, BinaryOp bop)
            {
                utls::for_range_i<shape_idx::front_t<shape>::value>(
                    [&](auto j)
                    {
                        auto subj = x_sub<j>(v);
                        inplace_element_wise_op(r, subj, bop);
                    });
            }
        };
    } // namespace details

    template <typename T, typename BinaryOp>
    _NODISCARD inline constexpr auto accumulate(const T &v, BinaryOp bop, value_type_t<T> initial)
    {
        using shape = dimension_t<T>;
        return details::accumulate_with_initialT<T, bool, BinaryOp, shape_idx::prod_v<shape> - 1>::result(v, bop, initial);
    }

    template <template <typename> class BinaryOp, typename T>
    _NODISCARD inline constexpr auto accumulate(const T &v, value_type_t<T> initial)
    {
        using Op = BinaryOp<value_type_t<T>>;
        return accumulate(v, Op{}, initial);
    }

    template <typename T, concepts::PieMask Tmask, typename BinaryOp>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    _NODISCARD inline constexpr auto accumulate_m(const T &v, const Tmask &mask, BinaryOp bop, value_type_t<T> initial)
    {
        using shape = dimension_t<T>;
        return details::accumulate_with_initialT<T, Tmask, BinaryOp, shape_idx::prod_v<shape> - 1>::result(v, bop, mask, initial);
    }

    template <template <typename> class BinaryOp, typename T, concepts::PieMask Tmask>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    inline constexpr auto accumulate_m(const T &v, const Tmask &mask, value_type_t<T> initial)
    {
        using Op = BinaryOp<value_type_t<T>>;
        return accumulate_m(v, mask, Op{}, initial);
    }

    template <t_axis AXIS, bool keepdims, typename T, typename BinaryOp, typename I>
        requires(shape_idx::is_covered_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<I>> &&
                 shape_idx::is_shape_broadcasting_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<I>>)
    _NODISCARD inline constexpr auto accumulate(const T &v, BinaryOp bop, const I &initial)
    {
        using result_shape = accumulate_result_shape_t<T, AXIS, keepdims>;
        using result_type = cpie::mpl::tensor<value_type_t<T>, result_shape>;
        result_type r;
        details::accumulate_axis_with_initialT<T, I, result_type, bool, BinaryOp, shape_idx::axis_v<dimension_t<T>,AXIS>>::apply(v, true, r, bop, initial);
        return result_type{r};
    }

    template <t_axis AXIS, template <typename> class BinaryOp, bool keepdims, typename T, typename I>
        requires(shape_idx::is_covered_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<I>> &&
                 shape_idx::is_shape_broadcasting_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<I>>)
    _NODISCARD inline constexpr auto accumulate(const T &v, const I &initial)
    {

        using Op = BinaryOp<value_type_t<T>>;
        return accumulate<AXIS, keepdims>(v, Op{}, initial);
    }

    template <t_axis AXIS, bool keepdims, typename T, typename Result, typename BinaryOp, typename I>
        requires(std::is_same_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>> &&
                 shape_idx::is_covered_v<dimension_t<Result>, dimension_t<I>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<Result>, dimension_t<I>>)
    inline constexpr void Accumulate(const T &v, Result &r, BinaryOp bop, const I &initial)
    {
        details::accumulate_axis_with_initialT<T, I, Result, bool, BinaryOp, shape_idx::axis_v<dimension_t<T>,AXIS>>::apply(v, true, r, bop, initial);
    }

    template <t_axis AXIS, template <typename> class BinaryOp, bool keepdims, typename T, typename Result, typename I>
        requires(std::is_same_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>> &&
                 shape_idx::is_covered_v<dimension_t<Result>, dimension_t<I>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<Result>, dimension_t<I>>)
    inline constexpr void Accumulate(const T &v, Result &r, const I &initial)
    {
        using Op = BinaryOp<value_type_t<T>>;
        Accumulate<AXIS, keepdims>(v, r, Op{}, initial);
    }

    template <t_axis AXIS, bool keepdims, typename T, concepts::PieMask Tmask, typename BinaryOp, typename I>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>> &&
                 shape_idx::is_covered_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<I>> &&
                 shape_idx::is_shape_broadcasting_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<I>>)
    _NODISCARD inline constexpr auto accumulate_m(const T &v, const Tmask &mask, BinaryOp bop, const I &initial)
    {
        using result_shape = accumulate_result_shape_t<T, AXIS, keepdims>;
        using result_type = cpie::mpl::tensor<value_type_t<T>, result_shape>;
        result_type r;
        details::accumulate_axis_with_initialT<T, I, result_type, Tmask, BinaryOp, shape_idx::axis_v<dimension_t<T>,AXIS>>::apply(v, mask, r, bop, initial);
        return result_type{r};
    }

    template <t_axis AXIS, template <typename> class BinaryOp, bool keepdims, typename T, concepts::PieMask Tmask, typename I>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>> &&
                 shape_idx::is_covered_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<I>> &&
                 shape_idx::is_shape_broadcasting_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<I>>)
    inline constexpr auto accumulate_m(const T &v, const Tmask &mask, const I &initial)
    {
        using Op = BinaryOp<value_type_t<T>>;
        return accumulate_m<AXIS, keepdims>(v, mask, Op{}, initial);
    }

    template <t_axis AXIS, bool keepdims, typename T, typename Result, concepts::PieMask Tmask, typename BinaryOp, typename I>
        requires(std::is_same_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>> &&
                 shape_idx::is_covered_v<dimension_t<Result>, dimension_t<I>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<Result>, dimension_t<I>>)
    inline constexpr void Accumulate_m(const T &v, Result &r, const Tmask &mask, BinaryOp bop, const I &initial)
    {
        using result_shape = accumulate_result_shape_t<T, AXIS, keepdims>;
        details::accumulate_axis_with_initialT<T, I, Result, Tmask, BinaryOp, shape_idx::axis_v<dimension_t<T>,AXIS>>::apply(v, mask, r, bop, initial);
    }

    template <t_axis AXIS, template <typename> class BinaryOp, bool keepdims, typename T, typename Result, concepts::PieMask Tmask, typename I>
        requires(std::is_same_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>> &&
                 shape_idx::is_covered_v<dimension_t<Result>, dimension_t<I>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<Result>, dimension_t<I>>)
    inline constexpr void Accumulate_m(const T &v, Result &r, const Tmask &mask, const I &initial)
    {
        using Op = BinaryOp<value_type_t<T>>;
        Accumulate_m<AXIS, keepdims>(v, r, mask, Op{}, initial);
    }
}