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

            inline static constexpr auto result(const T &v, BinaryOpF op, const Tmask &mask)
            {
                auto pre_value = accumulateT<T, Tmask, BinaryOpF, Idx - 1>::result(v, op, mask);
                bool is_initialized = std::get<1>(pre_value);
                if (!is_initialized)
                    return std::tuple(get<Idx>(v), get<Idx>(mask));
                return get<msel>(mask) ? std::tuple(op(get<Idx>(v), std::get<0>(pre_value)), true) : pre_value;
            }

            inline static constexpr auto result(const T &v, BinaryOpF op)
            {
                return op(get<Idx>(v), accumulateT<T, Tmask, BinaryOpF, Idx - 1>::result(v, op));
            }
        };

        template <typename T, concepts::PieMask Tmask, typename BinaryOpF>
        struct accumulateT<T, Tmask, BinaryOpF, 0>
        {
            using shape = dimension_t<T>;

            inline static constexpr auto result(const T &v, BinaryOpF op, const Tmask &mask)
            {
                return std::tuple(get<0>(v), get<0>(mask));
            }

            inline static constexpr auto result(const T &v, BinaryOpF op)
            {
                return get<0>(v);
            }
        };

        template <typename T, typename I, typename R, concepts::PieMask Tmask, typename BinaryOp, size_t axis>
        struct accumulate_along_axisT
        {
            using shape = dimension_t<T>;
            using result_shape = dimension_t<R>;
            using for_shape = std::conditional_t<axis == 0, shape_idx::shape<1>, shape_idx::nfront_t<shape, axis>>;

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

#pragma endregion // accumulate
} // namespace cpie