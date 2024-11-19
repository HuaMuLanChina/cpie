namespace cpie::mpl::alg
{
    namespace details
    {
        template <typename T, concepts::PieMask Tmask, typename BinaryOpF, t_dimension Idx>
        struct accumulate_with_initial_inplaceT
        {
            using shape = dimension_t<T>;
            using mask_shape = dimension_t<Tmask>;
            using sel = shape_idx::map_linear_2_select_t<shape, Idx>;
            using msel = shape_idx::broadcasting_correspondence_t<mask_shape, shape, sel>;

            inline static constexpr auto result(T &v, BinaryOpF op, const Tmask &mask, const value_type_t<T> &initial)
            {
                auto pre_value = accumulate_with_initial_inplaceT<T, Tmask, BinaryOpF, Idx - 1>::result(v, op, mask, initial);
                bool masked = _get<msel>(mask);
                auto cur_value = masked ? op(_get<Idx>(v), pre_value) : pre_value;
                if (masked)
                    _set<Idx>(v, cur_value);
                return cur_value;
            }

            inline static constexpr auto result(T &v, BinaryOpF op, const value_type_t<T> &initial)
            {
                auto pre_value = accumulate_with_initial_inplaceT<T, Tmask, BinaryOpF, Idx - 1>::result(v, op, initial);
                auto cur_value = op(_get<Idx>(v), pre_value);
                _set<Idx>(v, cur_value);
                return cur_value;
            }
        };

        template <typename T, concepts::PieMask Tmask, typename BinaryOpF>
        struct accumulate_with_initial_inplaceT<T, Tmask, BinaryOpF, 0>
        {

            inline static constexpr auto result(T &v, BinaryOpF op, const Tmask &mask, const value_type_t<T> &initial)
            {
                auto cur_value = _get<0>(mask) ? op(_get<0>(v), initial) : initial;
                _set<0>(v, cur_value);
                return cur_value;
            }

            inline static constexpr auto result(T &v, BinaryOpF op, const value_type_t<T> &initial)
            {
                auto cur_value = op(_get<0>(v), initial);
                _set<0>(v, cur_value);
                return cur_value;
            }
        };

        template <typename T, typename I, typename R, concepts::PieMask Tmask, typename BinaryOp, t_normalized_axis R_AXIS>
            requires(!is_const_v<T>)
        struct accumulate_axis_with_initial_inplaceT
        {
            using shape = dimension_t<T>;
            using result_shape = dimension_t<R>;
            using for_shape = std::conditional_t<R_AXIS == 0, shape_idx::shape<1>, shape_idx::nfront_t<shape, R_AXIS>>;

            inline static constexpr void apply(T &v, const Tmask &mask, R &r, BinaryOp bop, const I &initial)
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

            inline static constexpr void _apply(T &v, const Tmask &mask, R &r, BinaryOp bop)
            {
                utls::for_shape_i<for_shape>(
                    [&](auto... i)
                    {
                        using mask_shape = dimension_t<Tmask>;
                        using mapping_shape = shape_idx::pop_nback_t<shape, shape::size() - sizeof...(i)>;
                        using padding_mask_shape = typename std::conditional_t<(shape::size() > mask_shape::size()), shape_idx::details::alignr_paddingT<shape, mask_shape>, dimension<Tmask>>::type;
                        using mapping_mask_shape = shape_idx::pop_nback_t<padding_mask_shape, shape::size() - sizeof...(i)>;
                        using mask_select = shape_idx::broadcasting_correspondence_t<mapping_mask_shape, mapping_shape, shape_idx::select<i...>>;
                        auto subi = v_sub<i...>(v);
                        auto subi_r = v_sub<i...>(r);
                        auto padding_mask = x_reshape<padding_mask_shape>(mask);
                        auto subi_m = x_sub<mask_select>(padding_mask);
                        accumulate_axis_with_initial_inplaceT<decltype(subi), I, decltype(subi_r), decltype(subi_m), BinaryOp, 0>::_apply(subi, subi_m, subi_r, bop);
                    });
            }

            inline static constexpr void _apply(T &v, R &r, BinaryOp bop)
            {
                utls::for_shape_i<for_shape>(
                    [&](auto... i)
                    {
                        auto subi = v_sub<i...>(v);
                        auto subi_r = v_sub<i...>(r);
                        accumulate_axis_with_initial_inplaceT<decltype(subi), I, decltype(subi_r), Tmask, BinaryOp, 0>::_apply(subi, subi_r, bop);
                    });
            }
        };

        template <typename T, typename I, typename R, concepts::PieMask Tmask, typename BinaryOp>
            requires(!is_const_v<T>)
        struct accumulate_axis_with_initial_inplaceT<T, I, R, Tmask, BinaryOp, 0>
        {
            using shape = dimension_t<T>;
            using result_shape = dimension_t<R>;

            inline static constexpr void apply(T &v, const Tmask &mask, R &r, BinaryOp bop, const I &initial)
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

            inline static constexpr void _apply(T &v, const Tmask &mask, R &r, BinaryOp bop)
            {
                utls::for_range_i<shape_idx::front_t<shape>::value>(
                    [&](auto j)
                    {
                        using mapping_shape = shape_idx::pop_nback_t<shape, shape::size() - 1>;
                        using mask_shape = dimension_t<Tmask>;
                        // shape::size() > mask_shape::size() 就对mask做padding，前面补1与shape对齐，否者直接用mask因为get的索引不会outshape
                        using padding_mask_shape = typename std::conditional_t<(shape::size() > mask_shape::size()), shape_idx::details::alignr_paddingT<shape, mask_shape>, dimension<Tmask>>::type;
                        using mapping_mask_shape = shape_idx::pop_nback_t<padding_mask_shape, shape::size() - 1>;
                        using mask_select = shape_idx::broadcasting_correspondence_t<mapping_mask_shape, mapping_shape, shape_idx::select<j>>;
                        auto subj = v_sub<j>(v);
                        auto padding_mask = x_reshape<padding_mask_shape>(mask);
                        auto subj_mask = x_sub<mask_select>(padding_mask);
                        inplace_element_wise_mop(r, subj, subj_mask, bop);
                        inplace_element_wise_mop<functional::binary::pick_2nd>(subj, r, subj_mask);
                    });
            }

            inline static constexpr void _apply(T &v, R &r, BinaryOp bop)
            {
                utls::for_range_i<shape_idx::front_t<shape>::value>(
                    [&](auto j)
                    {
                        auto subj = v_sub<j>(v);
                        inplace_element_wise_op(r, subj, bop);
                        inplace_element_wise_op<functional::binary::pick_2nd>(subj, r);
                    });
            }
        };
    } // namespace details

    template <typename T, typename BinaryOp>
    inline constexpr auto accumulate_inplace(T &v, BinaryOp bop, value_type_t<T> initial)
    {
        using shape = dimension_t<T>;
        return details::accumulate_with_initial_inplaceT<T, bool, BinaryOp, shape_idx::prod_v<shape> - 1>::result(v, bop, initial);
    }

    template <template <typename> class BinaryOp, typename T>
    inline constexpr auto accumulate_inplace(T &v, value_type_t<T> initial)
    {
        using Op = BinaryOp<value_type_t<T>>;
        return accumulate_inplace(v, Op{}, initial);
    }

    template <typename T, concepts::PieMask Tmask, typename BinaryOp>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    inline constexpr void accumulate_m_inplace(T &v, const Tmask &mask, BinaryOp bop, value_type_t<T> initial)
    {
        using shape = dimension_t<T>;
        details::accumulate_with_initial_inplaceT<T, Tmask, BinaryOp, shape_idx::prod_v<shape> - 1>::result(v, bop, mask, initial);
    }

    template <template <typename> class BinaryOp, typename T, concepts::PieMask Tmask>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    inline constexpr void accumulate_m_inplace(T &v, const Tmask &mask, value_type_t<T> initial)
    {
        using Op = BinaryOp<value_type_t<T>>;
        accumulate_m_inplace(v, mask, Op{}, initial);
    }

    template <t_axis AXIS, bool keepdims, typename T, typename BinaryOp, typename I>
        requires(shape_idx::is_covered_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<I>> &&
                 shape_idx::is_shape_broadcasting_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<I>>)
    inline constexpr auto accumulate_inplace(T &v, BinaryOp bop, const I &initial)
    {
        using result_shape = accumulate_result_shape_t<T, AXIS, keepdims>;
        using result_type = cpie::mpl::tensor<value_type_t<T>, result_shape>;
        result_type r;
        details::accumulate_axis_with_initial_inplaceT<T, I, result_type, bool, BinaryOp, shape_idx::axis_v<dimension_t<T>, AXIS>>::apply(v, true, r, bop, initial);
        return result_type{r};
    }

    template <t_axis AXIS, template <typename> class BinaryOp, bool keepdims, typename T, typename I>
        requires(shape_idx::is_covered_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<I>> &&
                 shape_idx::is_shape_broadcasting_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<I>>)
    inline constexpr auto accumulate_inplace(T &v, const I &initial)
    {
        using Op = BinaryOp<value_type_t<T>>;
        accumulate_inplace<AXIS, keepdims>(v, Op{}, initial);
    }

    template <t_axis AXIS, bool keepdims, typename T, typename Result, typename BinaryOp, typename I>
        requires(std::is_same_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>> &&
                 shape_idx::is_covered_v<dimension_t<Result>, dimension_t<I>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<Result>, dimension_t<I>>)
    inline constexpr void Accumulate_inplace(T &v, Result &r, BinaryOp bop, const I &initial)
    {
        details::accumulate_axis_with_initial_inplaceT<T, I, Result, bool, BinaryOp, shape_idx::axis_v<dimension_t<T>, AXIS>>::apply(v, true, r, bop, initial);
    }

    template <t_axis AXIS, template <typename> class BinaryOp, bool keepdims, typename T, typename Result, typename I>
        requires(std::is_same_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>> &&
                 shape_idx::is_covered_v<dimension_t<Result>, dimension_t<I>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<Result>, dimension_t<I>>)
    inline constexpr void Accumulate_inplace(T &v, Result &r, const I &initial)
    {
        using Op = BinaryOp<value_type_t<T>>;
        Accumulate_inplace<AXIS, keepdims>(v, r, Op{}, initial);
    }

    template <t_axis AXIS, bool keepdims, typename T, concepts::PieMask Tmask, typename BinaryOp, typename I>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>> &&
                 shape_idx::is_covered_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<I>> &&
                 shape_idx::is_shape_broadcasting_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<I>>)
    inline constexpr auto accumulate_m_inplace(T &v, const Tmask &mask, BinaryOp bop, const I &initial)
    {
        using result_shape = accumulate_result_shape_t<T, AXIS, keepdims>;
        using result_type = cpie::mpl::tensor<value_type_t<T>, result_shape>;
        result_type r;
        details::accumulate_axis_with_initial_inplaceT<T, I, result_type, Tmask, BinaryOp, shape_idx::axis_v<dimension_t<T>, AXIS>>::apply(v, mask, r, bop, initial);
        return result_type{r};
    }

    template <t_axis AXIS, template <typename> class BinaryOp, bool keepdims, typename T, concepts::PieMask Tmask, typename I>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>> &&
                 shape_idx::is_covered_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<I>> &&
                 shape_idx::is_shape_broadcasting_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<I>>)
    inline constexpr auto accumulate_m_inplace(T &v, const Tmask &mask, const I &initial)
    {
        using Op = BinaryOp<value_type_t<T>>;
        return accumulate_m_inplace<AXIS, keepdims>(v, mask, Op{}, initial);
    }

    template <t_axis AXIS, bool keepdims, typename T, typename Result, concepts::PieMask Tmask, typename BinaryOp, typename I>
        requires(std::is_same_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>> &&
                 shape_idx::is_covered_v<dimension_t<Result>, dimension_t<I>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<Result>, dimension_t<I>>)
    inline constexpr void Accumulate_m_inplace(T &v, Result &r, const Tmask &mask, BinaryOp bop, const I &initial)
    {
        using result_shape = accumulate_result_shape_t<T, AXIS, keepdims>;
        details::accumulate_axis_with_initial_inplaceT<T, I, Result, Tmask, BinaryOp, shape_idx::axis_v<dimension_t<T>, AXIS>>::apply(v, mask, r, bop, initial);
    }

    template <t_axis AXIS, template <typename> class BinaryOp, bool keepdims, typename T, typename Result, concepts::PieMask Tmask, typename I>
        requires(std::is_same_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>> &&
                 shape_idx::is_covered_v<dimension_t<Result>, dimension_t<I>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<Result>, dimension_t<I>>)
    inline constexpr void Accumulate_m_inplace(T &v, Result &r, const Tmask &mask, const I &initial)
    {
        using Op = BinaryOp<value_type_t<T>>;
        Accumulate_m_inplace<AXIS, keepdims>(v, r, mask, Op{}, initial);
    }

} // namespace cpie::mpl::alg
