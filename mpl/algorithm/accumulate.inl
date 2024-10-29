#include "mpl/common_defines.hpp"
#include "mpl/tensor/tensor.hxx"
#include "mpl/tensor/views.hxx"
#include "mpl/shape.hpp"
#include "mpl/utls/for_range_i.hxx"
#include "mpl/utls/for_shape_i.hpp"
#include "mpl/algorithm/element_wise.hpp"
#include "mpl/algorithm/broadcasting.hpp"
#include "mpl/functional/binary/functional_op.hpp"
#include "mpl/slice.hpp"

namespace cpie::mpl::alg
{
    namespace details
    {
        template <typename T, size_t axis, bool keepdims>
        struct accumulate_result_shapeT
        {
        };

        template <typename T, size_t axis>
        struct accumulate_result_shapeT<T, axis, false>
        {
            using D = dimension_t<T>;
            using type = std::conditional_t<D::size() == 1 && axis == 0, shape_idx::shape<1>, shape_idx::remove_nth_t<D, axis>>;
        };

        template <typename T, size_t axis>
        struct accumulate_result_shapeT<T, axis, true>
        {
            using type = shape_idx::set_nth_t<dimension_t<T>, axis, 1>;
        };

        /*TODO: Change to utls::for_X_i for furthure opt?*/
        template <typename T, concepts::PieMask Tmask, typename BinaryOpF, t_dimension Idx>
        struct accumulateT
        {
            using shape = dimension_t<T>;
            using mask_shape = dimension_t<Tmask>;
            using broad_casting_shape = shape_idx::broadcasting_shape_t<shape, mask_shape>;
            using sel = shape_idx::map_linear_2_select_t<shape, Idx>;
            using msel = shape_idx::broadcasting_correspondence_t<mask_shape, shape, sel>;
            inline static constexpr auto result(const T &v, BinaryOpF op, const Tmask &mask, const value_type_t<T> &initial)
            {
                return get<msel>(mask) ? op(get<Idx>(v), accumulateT<T, Tmask, BinaryOpF, Idx - 1>::result(v, op, mask, initial)) : accumulateT<T, Tmask, BinaryOpF, Idx - 1>::result(v, op, mask, initial);
            }

            inline static constexpr void apply_inplace(T &v, BinaryOpF op, const Tmask &mask, const value_type_t<T> &initial)
            {
                accumulateT<T, Tmask, BinaryOpF, Idx - 1>::apply_inplace(v, op, mask, initial);
                set<Idx>(v, get<msel>(mask) ? op(get<Idx>(v), get<Idx - 1>(v)) : get<Idx - 1>(v));
            }

            inline static constexpr auto result(const T &v, BinaryOpF op, const value_type_t<T> &initial)
            {
                return op(get<Idx>(v), accumulateT<T, Tmask, BinaryOpF, Idx - 1>::result(v, op, initial));
            }

            inline static constexpr void apply_inplace(T &v, BinaryOpF op, const value_type_t<T> &initial)
            {
                accumulateT<T, Tmask, BinaryOpF, Idx - 1>::apply_inplace(v, op, initial);
                set<Idx>(v, op(get<Idx>(v), get<Idx - 1>(v)));
            }
        };

        template <typename T, concepts::PieMask Tmask, typename BinaryOpF>
        struct accumulateT<T, Tmask, BinaryOpF, 0>
        {
            using shape = dimension_t<T>;
            inline static constexpr auto result(const T &v, BinaryOpF op, const Tmask &mask, const value_type_t<T> &initial)
            {
                return get<0>(mask) ? op(get<0>(v), initial) : initial;
            }

            inline static constexpr void apply_inplace(T &v, BinaryOpF op, const Tmask &mask, const value_type_t<T> &initial)
            {
                set<0>(v, get<0>(mask) ? op(get<0>(v), initial) : initial);
            }

            inline static constexpr auto result(const T &v, BinaryOpF op, const value_type_t<T> &initial)
            {
                return op(get<0>(v), initial);
            }

            inline static constexpr void apply_inplace(T &v, BinaryOpF op, const value_type_t<T> &initial)
            {
                set<0>(v, op(get<0>(v), initial));
            }
        };

        template <typename T, typename I, typename R, concepts::PieMask Tmask, typename BinaryOp, size_t axis>
        struct accumulate_along_axisT
        {
            using shape = dimension_t<T>;
            using result_shape = dimension_t<R>;
            using for_shape = std::conditional_t<axis == 0, shape_idx::shape<1>, shape_idx::nfront_t<shape, axis>>;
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

            inline static constexpr void apply_inplace(T &v, const Tmask &mask, R &r, BinaryOp bop, const I &initial)
            {
                inplace_shape_broadcasting_op<functional::binary::pick_2nd>(r, initial);
                if constexpr (std::is_same_v<Tmask, bool>)
                {
                    if (mask)
                        _apply_inplace(v, r, bop);
                }
                else
                {
                    _apply_inplace(v, mask, r, bop);
                }
            }

            inline static constexpr void _apply(const T &v, const Tmask &mask, R &r, BinaryOp bop)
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
                                auto cview_slc = x_slice<slices>(v);
                                auto padding_mask = x_reshape<padding_mask_shape>(mask);
                                auto mask_slc = x_slice<mask_slice>(padding_mask);
                                auto result_slc = v_slice<rslices>(r);
                                inplace_element_wise_mop(result_slc, cview_slc, mask_slc, bop);
                            });
                    });
            }

            inline static constexpr void _apply_inplace(T &v, const Tmask &mask, R &r, BinaryOp bop)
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
                                auto view_slc = v_slice<slices>(v);
                                auto padding_mask = x_reshape<padding_mask_shape>(mask);
                                auto mask_slc = x_slice<mask_slice>(padding_mask);
                                auto result_slc = v_slice<rslices>(r);
                                inplace_element_wise_mop(result_slc, view_slc, mask_slc, bop);
                                inplace_element_wise_op<functional::binary::pick_2nd>(view_slc, result_slc);
                            });
                    });
            }

            inline static constexpr void _apply(const T &v, R &r, BinaryOp bop)
            {
                utls::for_shape_i<for_shape>(
                    [&](auto... i)
                    {
                        utls::for_range_i<shape_idx::nth_t<shape, axis>::value>(
                            [&](auto j)
                            {
                                using slices = std::conditional_t<axis == 0, views::shape_slc::lranges_from_idx<shape, j>, views::shape_slc::lranges_from_idx<shape, i..., j>>;
                                using rslices = std::conditional_t<axis == 0, type_list::repeat_t<views::shape_slc::lrange0, result_shape::size()>, views::shape_slc::lranges_from_idx<result_shape, i...>>;
                                auto cview_slc = x_slice<slices>(v);
                                auto result_slc = v_slice<rslices>(r);
                                inplace_element_wise_op(result_slc, cview_slc, bop);
                            });
                    });
            }

            inline static constexpr void _apply_inplace(T &v, R &r, BinaryOp bop)
            {
                utls::for_shape_i<for_shape>(
                    [&](auto... i)
                    {
                        utls::for_range_i<shape_idx::nth_t<shape, axis>::value>(
                            [&](auto j)
                            {
                                using slices = views::shape_slc::lranges_from_idx<shape, i..., j>;
                                using rslices = views::shape_slc::lranges_from_idx<result_shape, i...>;
                                auto view_slc = v_slice<slices>(v);
                                auto result_slc = v_slice<rslices>(r);
                                inplace_element_wise_op(result_slc, view_slc, bop);
                                inplace_element_wise_op<functional::binary::pick_2nd>(view_slc, result_slc);
                            });
                    });
            }
        };

        template <typename T, typename I, typename R, concepts::PieMask Tmask, typename BinaryOp>
        struct accumulate_along_axisT<T, I, R, Tmask, BinaryOp, 0>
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
                        std::cout << type_name<padding_mask_shape> << type_name<mask_select> << std::endl;
                        // repr(mask);
                        // repr(padding_mask);
                        // repr(subj_mask);
                        // utls::for_range_ib_inplace<shape_idx::prod_v<dimension_t<R>>>(r, subj, subj_mask, bop);
                        // utls::for_range_ib<0, shape_idx::prod_v<dimension_t<R>>>(r, r, subj, subj_mask, bop);
                        // inplace_element_wise_mop(r, subj, subj_mask, bop);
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

            inline static constexpr void apply_inplace(T &v, const Tmask &mask, R &r, BinaryOp bop, const I &initial)
            {
                inplace_shape_broadcasting_op<functional::binary::pick_2nd>(r, initial);
                if constexpr (std::is_same_v<Tmask, bool>)
                {
                    if (mask)
                        _apply_inplace(v, r, bop);
                }
                else
                {
                    _apply_inplace(v, mask, r, bop);
                }
            }

            inline static constexpr void _apply_inplace(T &v, const Tmask &mask, R &r, BinaryOp bop)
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
                        inplace_element_wise_op<functional::binary::pick_2nd>(subj, r);
                    });
            }

            inline static constexpr void _apply_inplace(T &v, R &r, BinaryOp bop)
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
#pragma region accumulate

    template <typename T, typename BinaryOp>
    _NODISCARD inline constexpr auto accumulate(const T &v, BinaryOp bop, value_type_t<T> initial)
    {
        using shape = dimension_t<T>;
        return details::accumulateT<T, bool, BinaryOp, shape_idx::prod_v<shape> - 1>::result(v, bop, initial);
    }

    template <template <typename> class BinaryOp, typename T>
    _NODISCARD inline constexpr auto accumulate(const T &v, value_type_t<T> initial)
    {
        using Op = BinaryOp<value_type_t<T>>;
        return accumulate(v, Op{}, initial);
    }

    template <typename T, typename BinaryOp>
    inline constexpr void accumulate_inplace(T &v, BinaryOp bop, value_type_t<T> initial)
    {
        using shape = dimension_t<T>;
        details::accumulateT<T, bool, BinaryOp, shape_idx::prod_v<shape> - 1>::apply_inplace(v, bop, initial);
    }

    template <template <typename> class BinaryOp, typename T>
    inline constexpr void accumulate_inplace(T &v, value_type_t<T> initial)
    {
        using Op = BinaryOp<value_type_t<T>>;
        accumulate_inplace(v, Op{}, initial);
    }

    template <size_t axis, bool keepdims, typename T, typename BinaryOp, typename I>
        requires(shape_idx::is_covered_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<I>> &&
                 shape_idx::is_shape_broadcasting_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<I>>)
    _NODISCARD inline constexpr auto accumulate(const T &v, BinaryOp bop, const I &initial)
    {
        using result_shape = accumulate_result_shape_t<T, axis, keepdims>;
        using result_type = cpie::mpl::tensor<value_type_t<T>, result_shape>;
        result_type r;
        details::accumulate_along_axisT<T, I, result_type, bool, BinaryOp, axis>::apply(v, true, r, bop, initial);
        return result_type{r};
    }

    template <size_t axis, template <typename> class BinaryOp, bool keepdims, typename T, typename I>
        requires(shape_idx::is_covered_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<I>> &&
                 shape_idx::is_shape_broadcasting_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<I>>)
    _NODISCARD inline constexpr auto accumulate(const T &v, const I &initial)
    {

        using Op = BinaryOp<value_type_t<T>>;
        return accumulate<axis, keepdims>(v, Op{}, initial);
    }

    template <size_t axis, bool keepdims, typename T, typename BinaryOp, typename I>
        requires(shape_idx::is_covered_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<I>> &&
                 shape_idx::is_shape_broadcasting_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<I>>)
    inline constexpr auto accumulate_inplace(T &v, BinaryOp bop, const I &initial)
    {
        using result_shape = accumulate_result_shape_t<T, axis, keepdims>;
        using result_type = cpie::mpl::tensor<value_type_t<T>, result_shape>;
        result_type r;
        details::accumulate_along_axisT<T, I, result_type, bool, BinaryOp, axis>::apply_inplace(v, true, r, bop, initial);
        return result_type{r};
    }

    template <size_t axis, template <typename> class BinaryOp, bool keepdims, typename T, typename I>
        requires(shape_idx::is_covered_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<I>> &&
                 shape_idx::is_shape_broadcasting_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<I>>)
    inline constexpr auto accumulate_inplace(T &v, const I &initial)
    {
        using Op = BinaryOp<value_type_t<T>>;
        accumulate_inplace<axis, keepdims>(v, Op{}, initial);
    }

    template <size_t axis, bool keepdims, typename T, typename Result, typename BinaryOp, typename I>
        requires(std::is_same_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<Result>> &&
                 shape_idx::is_covered_v<dimension_t<Result>, dimension_t<I>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<Result>, dimension_t<I>>)
    inline constexpr void Accumulate(const T &v, Result &r, BinaryOp bop, const I &initial)
    {
        details::accumulate_along_axisT<T, I, Result, bool, BinaryOp, axis>::apply(v, true, r, bop, initial);
    }

    template <size_t axis, template <typename> class BinaryOp, bool keepdims, typename T, typename Result, typename I>
        requires(std::is_same_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<Result>> &&
                 shape_idx::is_covered_v<dimension_t<Result>, dimension_t<I>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<Result>, dimension_t<I>>)
    inline constexpr void Accumulate(const T &v, Result &r, const I &initial)
    {
        using Op = BinaryOp<value_type_t<T>>;
        Accumulate<axis, keepdims>(v, r, Op{}, initial);
    }

    template <size_t axis, bool keepdims, typename T, typename Result, typename BinaryOp, typename I>
        requires(std::is_same_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<Result>> &&
                 shape_idx::is_covered_v<dimension_t<Result>, dimension_t<I>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<Result>, dimension_t<I>>)
    inline constexpr void Accumulate_inplace(T &v, Result &r, BinaryOp bop, const I &initial)
    {
        details::accumulate_along_axisT<T, I, Result, bool, BinaryOp, axis>::apply_inplace(v, true, r, bop, initial);
    }

    template <size_t axis, template <typename> class BinaryOp, bool keepdims, typename T, typename Result, typename I>
        requires(std::is_same_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<Result>> &&
                 shape_idx::is_covered_v<dimension_t<Result>, dimension_t<I>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<Result>, dimension_t<I>>)
    inline constexpr void Accumulate_inplace(T &v, Result &r, const I &initial)
    {
        using Op = BinaryOp<value_type_t<T>>;
        Accumulate_inplace<axis, keepdims>(v, r, Op{}, initial);
    }

    template <typename T, concepts::PieMask Tmask, typename BinaryOp>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    _NODISCARD inline constexpr auto accumulate_m(const T &v, const Tmask &mask, BinaryOp bop, value_type_t<T> initial)
    {
        using shape = dimension_t<T>;
        return details::accumulateT<T, Tmask, BinaryOp, shape_idx::prod_v<shape> - 1>::result(v, bop, mask, initial);
    }

    template <template <typename> class BinaryOp, typename T, concepts::PieMask Tmask>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    inline constexpr auto accumulate_m(const T &v, const Tmask &mask, value_type_t<T> initial)
    {
        using Op = BinaryOp<value_type_t<T>>;
        return accumulate_m(v, mask, Op{}, initial);
    }

    template <typename T, concepts::PieMask Tmask, typename BinaryOp>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    inline constexpr void accumulate_m_inplace(T &v, const Tmask &mask, BinaryOp bop, value_type_t<T> initial)
    {
        using shape = dimension_t<T>;
        details::accumulateT<T, Tmask, BinaryOp, shape_idx::prod_v<shape> - 1>::apply_inplace(v, bop, mask, initial);
    }

    template <template <typename> class BinaryOp, typename T, concepts::PieMask Tmask>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    inline constexpr void accumulate_m_inplace(T &v, const Tmask &mask, value_type_t<T> initial)
    {
        using Op = BinaryOp<value_type_t<T>>;
        accumulate_m_inplace(v, mask, Op{}, initial);
    }

    template <size_t axis, bool keepdims, typename T, concepts::PieMask Tmask, typename BinaryOp, typename I>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>> &&
                 shape_idx::is_covered_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<I>> &&
                 shape_idx::is_shape_broadcasting_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<I>>)
    _NODISCARD inline constexpr auto accumulate_m(const T &v, const Tmask &mask, BinaryOp bop, const I &initial)
    {
        using result_shape = accumulate_result_shape_t<T, axis, keepdims>;
        using result_type = cpie::mpl::tensor<value_type_t<T>, result_shape>;
        result_type r;
        details::accumulate_along_axisT<T, I, result_type, Tmask, BinaryOp, axis>::apply(v, mask, r, bop, initial);
        return result_type{r};
    }

    template <size_t axis, template <typename> class BinaryOp, bool keepdims, typename T, concepts::PieMask Tmask, typename I>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>> &&
                 shape_idx::is_covered_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<I>> &&
                 shape_idx::is_shape_broadcasting_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<I>>)
    inline constexpr auto accumulate_m(const T &v, const Tmask &mask, const I &initial)
    {
        using Op = BinaryOp<value_type_t<T>>;
        return accumulate_m<axis, keepdims>(v, mask, Op{}, initial);
    }

    template <size_t axis, bool keepdims, typename T, concepts::PieMask Tmask, typename BinaryOp, typename I>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>> &&
                 shape_idx::is_covered_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<I>> &&
                 shape_idx::is_shape_broadcasting_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<I>>)
    inline constexpr auto accumulate_m_inplace(T &v, const Tmask &mask, BinaryOp bop, const I &initial)
    {
        using result_shape = accumulate_result_shape_t<T, axis, keepdims>;
        using result_type = cpie::mpl::tensor<value_type_t<T>, result_shape>;
        result_type r;
        details::accumulate_along_axisT<T, I, result_type, Tmask, BinaryOp, axis>::apply_inplace(v, mask, r, bop, initial);
        return result_type{r};
    }

    template <size_t axis, template <typename> class BinaryOp, bool keepdims, typename T, concepts::PieMask Tmask, typename I>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>> &&
                 shape_idx::is_covered_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<I>> &&
                 shape_idx::is_shape_broadcasting_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<I>>)
    inline constexpr auto accumulate_m_inplace(T &v, const Tmask &mask, const I &initial)
    {
        using Op = BinaryOp<value_type_t<T>>;
        return accumulate_m_inplace<axis, keepdims>(v, mask, Op{}, initial);
    }

    template <size_t axis, bool keepdims, typename T, typename Result, concepts::PieMask Tmask, typename BinaryOp, typename I>
        requires(std::is_same_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<Result>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>> &&
                 shape_idx::is_covered_v<dimension_t<Result>, dimension_t<I>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<Result>, dimension_t<I>>)
    inline constexpr void Accumulate_m(const T &v, Result &r, const Tmask &mask, BinaryOp bop, const I &initial)
    {
        using result_shape = accumulate_result_shape_t<T, axis, keepdims>;
        details::accumulate_along_axisT<T, I, Result, Tmask, BinaryOp, axis>::apply(v, mask, r, bop, initial);
    }

    template <size_t axis, template <typename> class BinaryOp, bool keepdims, typename T, typename Result, concepts::PieMask Tmask, typename I>
        requires(std::is_same_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<Result>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>> &&
                 shape_idx::is_covered_v<dimension_t<Result>, dimension_t<I>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<Result>, dimension_t<I>>)
    inline constexpr void Accumulate_m(const T &v, Result &r, const Tmask &mask, const I &initial)
    {
        using Op = BinaryOp<value_type_t<T>>;
        Accumulate_m<axis, keepdims>(v, r, mask, Op{}, initial);
    }

    template <size_t axis, bool keepdims, typename T, typename Result, concepts::PieMask Tmask, typename BinaryOp, typename I>
        requires(std::is_same_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<Result>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>> &&
                 shape_idx::is_covered_v<dimension_t<Result>, dimension_t<I>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<Result>, dimension_t<I>>)
    inline constexpr void Accumulate_m_inplace(T &v, Result &r, const Tmask &mask, BinaryOp bop, const I &initial)
    {
        using result_shape = accumulate_result_shape_t<T, axis, keepdims>;
        details::accumulate_along_axisT<T, I, Result, Tmask, BinaryOp, axis>::apply_inplace(v, mask, r, bop, initial);
    }

    template <size_t axis, template <typename> class BinaryOp, bool keepdims, typename T, typename Result, concepts::PieMask Tmask, typename I>
        requires(std::is_same_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<Result>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>> &&
                 shape_idx::is_covered_v<dimension_t<Result>, dimension_t<I>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<Result>, dimension_t<I>>)
    inline constexpr void Accumulate_m_inplace(T &v, Result &r, const Tmask &mask, const I &initial)
    {
        using Op = BinaryOp<value_type_t<T>>;
        Accumulate_m_inplace<axis, keepdims>(v, r, mask, Op{}, initial);
    }
#pragma endregion // accumulate
} // namespace cpie