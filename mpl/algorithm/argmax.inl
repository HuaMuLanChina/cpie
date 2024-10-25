namespace cpie::mpl::alg
{
    namespace details
    {
        template <typename T, typename BinaryCompF, typename Tmask, t_dimension Idx>
        struct argmaxT
        {
            using shape = dimension_t<T>;
            using mask_shape = dimension_t<Tmask>;
            using broad_casting_shape = shape_idx::broadcasting_shape_t<shape, mask_shape>;
            using sel = shape_idx::map_linear_2_select_t<shape, Idx>;
            using msel = shape_idx::broadcasting_correspondence_t<mask_shape, shape, sel>;
            inline static constexpr auto result(const T &v, BinaryCompF op, const Tmask &mask)
            {
                auto pre_value = argmaxT<T, BinaryCompF, Tmask, Idx - 1>::result(v, op, mask);
                bool is_initialized = std::get<2>(pre_value);

                if (!is_initialized)
                    return std::tuple<t_dimension, value_type_t<T>, bool>(Idx, get<Idx>(v), get<Idx>(mask));

                if (get<msel>(mask) && is_initialized)
                    return op(get<Idx>(v), std::get<1>(pre_value)) ? std::tuple<t_dimension, value_type_t<T>, bool>(Idx, get<Idx>(v), true) : pre_value;
                else
                    return pre_value;
            }

            inline static constexpr auto result(const T &v, BinaryCompF op)
            {
                auto pre_value = argmaxT<T, BinaryCompF, Tmask, Idx - 1>::result(v, op);
                return op(get<Idx>(v), std::get<1>(pre_value)) ? std::tuple<t_dimension, value_type_t<T>>(Idx, get<Idx>(v)) : pre_value;
            }
        };

        template <typename T, typename BinaryOpF, typename Tmask>
        struct argmaxT<T, BinaryOpF, Tmask, 0>
        {
            using shape = dimension_t<T>;
            inline static constexpr auto result(const T &v, BinaryOpF op, const Tmask &mask)
            {
                return std::tuple<t_dimension, value_type_t<T>, bool>(0, get<0>(v), get<0>(mask));
            }

            inline static constexpr auto result(const T &v, BinaryOpF op)
            {
                return std::tuple<t_dimension, value_type_t<T>>(0, get<0>(v));
            }
        };

        template <typename T, typename R, template <typename> class BinaryOp, typename Tmask, size_t axis>
        struct argmax_along_axisT
        {
            using shape = dimension_t<T>;
            using result_shape = dimension_t<R>;
            using for_shape = std::conditional_t<axis == 0, shape_idx::shape<1>, shape_idx::nfront_t<shape, axis>>;
            inline static constexpr void apply(const T &v, const Tmask &mask, R &r)
            {
                if constexpr (std::is_same_v<Tmask, bool>)
                {
                    if (mask)
                        _apply(v, r);
                }
                else
                {
                    _apply(v, mask, r);
                }
            }

            inline static constexpr void _apply(const T &v, const Tmask &mask, R &r)
            {
                utls::for_shape_i<for_shape>(
                    [&](auto... i)
                    {
                        utls::for_range_i<shape_idx::nth_t<shape, axis>::value>(
                            [&](auto j)
                            {
                                /*这部分是用去掉具体计算部分的mapping shape去求lranges_from_select*/
                                using slices = views::shape_slc::lranges_from_idx<shape, i..., j>; // 将要被累加的部分
                                // 将shape去掉for_shape::size和1(axis轴)就是参与计算的大小,pop_nback去掉这个大小,就是shape中需要被slice选择的部分
                                using mapping_shape = shape_idx::pop_nback_t<shape, shape::size() - sizeof...(i) - 1>;

                                using rslices = views::shape_slc::lranges_from_idx<result_shape, i...>; // 累加的部分放入对应的result部分

                                using mask_shape = dimension_t<Tmask>;
                                // shape::size() > mask_shape::size() 就对mask做padding，前面补1与shape对齐，否者直接用mask因为get的索引不会outshape
                                using padding_mask_shape = typename std::conditional_t<(shape::size() > mask_shape::size()), shape_idx::details::alignr_paddingT<shape, mask_shape>, dimension<Tmask>>::type;
                                // 用与shape对齐后的padding_mask_shape同样的方法得到mapping_mask_shape
                                using mapping_mask_shape = shape_idx::pop_nback_t<padding_mask_shape, shape::size() - sizeof...(i) - 1>;
                                using mask_select = shape_idx::broadcasting_correspondence_t<mapping_mask_shape, mapping_shape, shape_idx::select<i..., j>>;
                                using mask_slice = views::shape_slc::lranges_from_select<padding_mask_shape, mask_select>;
                                // std::cout << type_name<mapping_shape> << type_name<shape_idx::select<i..., j>>  << type_name<padding_mask_shape> << type_name<mapping_mask_shape> << type_name<mask_select> << std::endl;
                                auto cview_slc = cv_slice<slices>(v);
                                auto padding_mask = cv_reshape<padding_mask_shape>(mask);
                                auto mask_slc = cv_slice<mask_slice>(padding_mask);
                                auto result_slc = v_slice<rslices>(r);
                                inplace_element_wise_mop<BinaryOp>(result_slc, cview_slc, mask_slc);
                            });
                    });
            }

            inline static constexpr void _apply(const T &v, R &r)
            {
                utls::for_shape_i<for_shape>(
                    [&](auto... i)
                    {
                        utls::for_range_i<shape_idx::nth_t<shape, axis>::value>(
                            [&](auto j)
                            {
                                using slices = views::shape_slc::lranges_from_idx<shape, i..., j>;
                                using rslices = views::shape_slc::lranges_from_idx<result_shape, i...>;
                                auto cview_slc = cv_slice<slices>(v);
                                auto result_slc = v_slice<rslices>(r);
                                inplace_element_wise_op<BinaryOp>(result_slc, cview_slc);
                            });
                    });
            }
        };
    } // namespace details

    template <typename T>
    _NODISCARD inline constexpr auto argmax(const T &v)
    {
        using Op = functional::binary::is_great_than<value_type_t<T>>;
        using shape = dimension_t<T>;
        auto x = details::argmaxT<T, Op, bool, shape_idx::prod_v<shape> - 1>::result(v, Op{});
        return std::get<0>(x);
    };

    template <size_t axis, bool keepdims, typename T>
    _NODISCARD inline constexpr auto argmax(const T &v)
    {
        using result_shape = argmax_result_shape_t<T, axis, keepdims>;
        using result_type = cpie::mpl::tensor<t_dimension, result_shape>;
        result_type r;
        details::argmax_along_axisT<T, result_type, functional::binary::is_great_than, bool, axis>::apply(v, true, r);
        return result_type{r};
    };

    template <size_t axis, bool keepdims, typename T, typename Result, typename I>
        requires(std::is_same_v<argmax_result_shape_t<T, axis, keepdims>, dimension_t<Result>>)
    inline constexpr void argmax(const T &v, Result &r, const I &initial) {};

    template <typename T, typename Tmask>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    _NODISCARD inline constexpr auto argmax_m(const T &v, const Tmask &mask)
    {
        using Op = functional::binary::is_great_than<value_type_t<T>>;
        using shape = dimension_t<T>;
        auto x = details::argmaxT<T, Op, Tmask, shape_idx::prod_v<shape> - 1>::result(v, Op{}, mask);
        return std::get<0>(x);
    };

    template <size_t axis, bool keepdims, typename T, typename Tmask, typename I>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    _NODISCARD inline constexpr auto argmax_m(const T &v, const Tmask &mask, const I &initial) {};

    template <size_t axis, bool keepdims, typename T, typename Result, typename Tmask, typename I>
        requires(std::is_same_v<argmax_result_shape_t<T, axis, keepdims>, dimension_t<Result>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    inline constexpr void Argmax_m(const T &v, Result &r, const Tmask &mask, const I &initial) {};
} // namespace cpie::mpl::alg