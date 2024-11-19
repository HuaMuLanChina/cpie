#include "mpl/common_defines.hxx"
#include "mpl/virtual_primary_template.hpp"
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
        template <typename T, t_axis AXIS, bool keepdims>
        struct accumulate_result_shapeT
        {
        };

        template <typename T, t_axis AXIS>
        struct accumulate_result_shapeT<T, AXIS, false>
        {
            using D = dimension_t<T>;
            using type = std::conditional_t<D::size() == 1 && AXIS == 0, shape_idx::shape<1>, shape_idx::remove_nth_t<D, AXIS>>;
        };

        template <typename T, t_axis AXIS>
        struct accumulate_result_shapeT<T, AXIS, true>
        {
            using type = shape_idx::set_nth_t<dimension_t<T>, AXIS, 1>;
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

            inline static constexpr auto result(const T &v, BinaryOpF op, const Tmask &mask)
            {
                auto pre_value = accumulateT<T, Tmask, BinaryOpF, Idx - 1>::result(v, op, mask);
                bool is_initialized = std::get<1>(pre_value);
                if (!is_initialized)
                    return std::tuple<value_type_t<T>, bool>(_get<Idx>(v), _get<msel>(mask));
                return _get<msel>(mask) ? std::tuple<value_type_t<T>, bool>(op(_get<Idx>(v), std::get<0>(pre_value)), true) : pre_value;
            }

            inline static constexpr auto result(const T &v, BinaryOpF op)
            {
                return op(_get<Idx>(v), accumulateT<T, Tmask, BinaryOpF, Idx - 1>::result(v, op));
            }
        };

        template <typename T, concepts::PieMask Tmask, typename BinaryOpF>
        struct accumulateT<T, Tmask, BinaryOpF, 0>
        {
            using shape = dimension_t<T>;

            inline static constexpr auto result(const T &v, BinaryOpF op, const Tmask &mask)
            {
                return std::tuple<value_type_t<T>, bool>(_get<0>(v), _get<0>(mask));
            }

            inline static constexpr auto result(const T &v, BinaryOpF op)
            {
                return _get<0>(v);
            }
        };

        template <typename T, typename R, concepts::PieMask Tmask, typename BinaryOp, bool keepdims, t_normalized_axis R_AXIS>
        struct accumulate_axisT
        {
            using shape = dimension_t<T>;
            using for_shape = shape_idx::nfront_t<shape, R_AXIS>;

            inline static constexpr void apply(const T &v, R &r, BinaryOp bop, const Tmask &mask)
            {
                if constexpr (std::is_same_v<Tmask, bool>)
                {
                    if (mask)
                        _apply(v, r, bop);
                }
                else
                {
                    _apply(v, r, bop, mask);
                }
            }

            inline static constexpr void _apply(const T &v, R &r, BinaryOp bop, const Tmask &mask)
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
                        accumulate_axisT<decltype(subi), decltype(subi_r), decltype(subi_m), BinaryOp, keepdims, 0>::_apply(subi, subi_r, bop, subi_m);
                    });
            }

            inline static constexpr void _apply(const T &v, R &r, BinaryOp bop)
            {
                utls::for_shape_i<for_shape>(
                    [&](auto... i)
                    {
                        auto subi = x_sub<i...>(v);
                        auto subi_r = v_sub<i...>(r);
                        accumulate_axisT<decltype(subi), decltype(subi_r), Tmask, BinaryOp, keepdims, 0>::_apply(subi, subi_r, bop);
                    });
            }
        };

        template <typename T, typename R, concepts::PieMask Tmask, typename BinaryOp, bool keepdims>
        struct accumulate_axisT<T, R, Tmask, BinaryOp, keepdims, 0>
        {
            using shape = dimension_t<T>;
            using result_shape = dimension_t<R>;
            inline static constexpr void apply(const T &v, R &r, BinaryOp bop, const Tmask &mask)
            {
                if constexpr (std::is_same_v<Tmask, bool>)
                {
                    if (mask)
                        _apply(v, r, bop);
                }
                else
                {
                    _apply(v, r, bop, mask);
                }
            }

            inline static constexpr void _apply(const T &v, R &r, BinaryOp bop, const Tmask &mask)
            {
                using shape = dimension_t<T>;
                using compute_shape = shape_idx::pop_front_t<shape>;
                using mask_shape = dimension_t<Tmask>;
                if constexpr (shape::size() == 1)
                {
                    auto acc = accumulateT<T, Tmask, BinaryOp, shape_idx::front_t<shape>::value - 1>::result(v, bop, mask);
                    _set<0>(r, std::get<1>(acc) ? std::get<0>(acc) : 0); // 整个轴都被mask false掉了就置0
                }
                else if constexpr (shape::size() == mask_shape::size())
                {
                    utls::for_shape_i<compute_shape>(
                        [&](auto... i) //[=] cap by value will make r to const R
                        {
                            using sel = std::conditional_t<keepdims, shape_idx::select<0, i...>, shape_idx::select<i...>>;
                            using slices = views::shape_slc::_lranges<views::shape_slc::_lrange0, views::shape_slc::_lrange1<i>...>;
                            using mapping_shape = shape_idx::pop_front_t<shape>;
                            using mapping_mask_shape = shape_idx::pop_front_t<mask_shape>;
                            using mask_select = shape_idx::broadcasting_correspondence_t<mapping_mask_shape, mapping_shape, shape_idx::select<i...>>;
                            using mask_slice = views::shape_slc::_lranges_from_select_r<mask_shape, mask_select>;
                            auto s = _x_slice<slices>(v);
                            auto m_slice = _x_slice<mask_slice>(mask);
                            auto acc = accumulateT<decltype(s), decltype(m_slice), BinaryOp, shape_idx::front_t<shape>::value - 1>::result(s, bop, m_slice);
                            _set<sel>(r, std::get<1>(acc) ? std::get<0>(acc) : 0); // 整个轴都被mask false掉了就置0
                        });
                }
                else
                    utls::for_shape_i<compute_shape>(
                        [&](auto... i) //[=] cap by value will make r to const R
                        {
                            using sel = std::conditional_t<keepdims, shape_idx::select<0, i...>, shape_idx::select<i...>>;
                            using slices = views::shape_slc::_lranges<views::shape_slc::_lrange0, views::shape_slc::_lrange1<i>...>;
                            using mapping_shape = shape_idx::pop_front_t<shape>;
                            // // shape::size() > mask_shape::size() 就对mask做padding，前面补1与shape对齐，否者直接用mask因为get的索引不会outshape
                            using padding_mask_shape = typename std::conditional_t<(shape::size() > mask_shape::size()), shape_idx::details::alignr_paddingT<shape, mask_shape>, dimension<Tmask>>::type;
                            using mapping_mask_shape = shape_idx::pop_nfront_t<padding_mask_shape, padding_mask_shape::size() - sizeof...(i)>;
                            using mask_select = shape_idx::broadcasting_correspondence_t<mapping_mask_shape, mapping_shape, shape_idx::select<i...>>;
                            using mask_slice = views::shape_slc::_lranges_from_select_r<padding_mask_shape, mask_select>;
                            auto s = _x_slice<slices>(v);
                            auto padding_mask = x_reshape<padding_mask_shape>(mask);
                            auto m_slice = _x_slice<mask_slice>(padding_mask);
                            auto acc = accumulateT<decltype(s), decltype(m_slice), BinaryOp, shape_idx::front_t<shape>::value - 1>::result(s, bop, m_slice);
                            _set<sel>(r, std::get<1>(acc) ? std::get<0>(acc) : 0); // 整个轴都被mask false掉了就置0
                        });
            }

            inline static constexpr void _apply(const T &v, R &r, BinaryOp bop)
            {
                auto sub0 = x_sub<0>(v);
                inplace_element_wise_op<functional::binary::pick_2nd>(r, sub0);
                if constexpr (shape_idx::front_t<shape>::value > 1)
                {
                    utls::for_range_i<1, shape_idx::front_t<shape>::value>(
                        [&](auto j)
                        {
                            auto subj = x_sub<j>(v);
                            inplace_element_wise_op(r, subj, bop);
                        });
                }
            }
        };
    } // namespace details
#pragma region accumulate

    template <typename T, typename BinaryOp>
    _NODISCARD inline constexpr auto accumulate(const T &v, BinaryOp bop)
    {
        using shape = dimension_t<T>;
        return details::accumulateT<T, bool, BinaryOp, shape_idx::prod_v<shape> - 1>::result(v, bop);
    }

    template <template <typename> class BinaryOp, typename T>
    _NODISCARD inline constexpr auto accumulate(const T &v)
    {
        using Op = BinaryOp<value_type_t<T>>;
        return accumulate(v, Op{});
    }
    //---------------------------------------------------------------------------------------------

    template <t_axis AXIS, bool keepdims, typename T, typename BinaryOp>
    _NODISCARD inline constexpr auto accumulate(const T &v, BinaryOp bop)
    {
        using result_shape = accumulate_result_shape_t<T, AXIS, keepdims>;
        using result_type = cpie::mpl::tensor<value_type_t<T>, result_shape>;
        result_type r;
        details::accumulate_axisT<T, result_type, bool, BinaryOp, keepdims, shape_idx::axis_v<dimension_t<T>,AXIS>>::apply(v, r, bop, true);
        return result_type{r};
    }

    template <t_axis AXIS, template <typename> class BinaryOp, bool keepdims, typename T>
    _NODISCARD inline constexpr auto accumulate(const T &v)
    {
        using Op = BinaryOp<value_type_t<T>>;
        return accumulate<AXIS, keepdims>(v, Op{});
    }

    //---------------------------------------------------------------------------------------------

    template <t_axis AXIS, bool keepdims, typename T, typename Result, typename BinaryOp>
        requires(std::is_same_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>>)
    inline constexpr void Accumulate(const T &v, Result &r, BinaryOp bop)
    {
        details::accumulate_axisT<T, Result, bool, BinaryOp, keepdims, shape_idx::axis_v<dimension_t<T>,AXIS>>::apply(v, r, bop, true);
    };

    template <t_axis AXIS, template <typename> class BinaryOp, bool keepdims, typename T, typename Result>
        requires(std::is_same_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>>)
    inline constexpr void Accumulate(const T &v, Result &r)
    {
        using Op = BinaryOp<value_type_t<T>>;
        Accumulate<AXIS, keepdims>(v, r, Op{});
    };

    //---------------------------------------------------------------------------------------------
    template <typename T, concepts::PieMask Tmask, typename BinaryOp>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    _NODISCARD inline constexpr auto accumulate_m(const T &v, const Tmask &mask, BinaryOp bop)
    {
        using shape = dimension_t<T>;
        auto x = details::accumulateT<T, Tmask, BinaryOp, shape_idx::prod_v<shape> - 1>::result(v, bop, mask);
        return std::get<0>(x);
    };

    template <template <typename> class BinaryOp, typename T, concepts::PieMask Tmask>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    _NODISCARD inline constexpr auto accumulate_m(const T &v, const Tmask &mask)
    {
        using Op = BinaryOp<value_type_t<T>>;
        return accumulate_m(v, mask, Op{});
    };

    //---------------------------------------------------------------------------------------------

    template <t_axis AXIS, bool keepdims, typename T, concepts::PieMask Tmask, typename BinaryOp>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    _NODISCARD inline constexpr auto accumulate_m(const T &v, const Tmask &mask, BinaryOp bop)
    {
        using result_shape = accumulate_result_shape_t<T, AXIS, keepdims>;
        using result_type = cpie::mpl::tensor<value_type_t<T>, result_shape>;
        result_type r;
        details::accumulate_axisT<T, result_type, Tmask, BinaryOp, keepdims, shape_idx::axis_v<dimension_t<T>,AXIS>>::apply(v, r, bop, mask);
        return result_type{r};
    };

    template <t_axis AXIS, template <typename> class BinaryOp, bool keepdims, typename T, concepts::PieMask Tmask>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    _NODISCARD inline constexpr auto accumulate_m(const T &v, const Tmask &mask)
    {
        using Op = BinaryOp<value_type_t<T>>;
        return accumulate_m<AXIS, keepdims>(v, mask, Op{});
    };

    //---------------------------------------------------------------------------------------------

    template <t_axis AXIS, bool keepdims, typename T, typename Result, concepts::PieMask Tmask, typename BinaryOp>
        requires(std::is_same_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    inline constexpr void Accumulate_m(const T &v, Result &r, const Tmask &mask, BinaryOp bop)
    {
        details::accumulate_axisT<T, Result, Tmask, BinaryOp, keepdims, shape_idx::axis_v<dimension_t<T>,AXIS>>::apply(v, r, bop, mask);
    };

    template <t_axis AXIS, template <typename> class BinaryOp, bool keepdims, typename T, typename Result, concepts::PieMask Tmask>
        requires(std::is_same_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    inline constexpr void Accumulate_m(const T &v, Result &r, const Tmask &mask)
    {
        using Op = BinaryOp<value_type_t<T>>;
        Accumulate_m<AXIS, keepdims>(v, r, mask, Op{});
    };
#pragma endregion // accumulate
} // namespace cpie