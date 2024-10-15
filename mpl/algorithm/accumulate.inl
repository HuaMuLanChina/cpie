#include "mpl/mpl_common_defines.hpp"
#include "mpl/tensor/tensor.hxx"
#include "mpl/tensor/views.hxx"
#include "mpl/shape.hpp"
#include "mpl/utls/for_range_i.hxx"
#include "mpl/utls/for_shape_i.hpp"
#include "mpl/algorithm/element_wise.hpp"
#include "mpl/functional/binary/functional_op.hpp"
#include "mpl/slice.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace alg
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
                    using type = shape_idx::remove_nth_t<dimension_t<T>, axis>;
                };

                template <typename T, size_t axis>
                struct accumulate_result_shapeT<T, axis, true>
                {
                    using type = shape_idx::set_nth_t<dimension_t<T>, axis, 1>;
                };

                template <typename T, typename BinaryOp, typename Tmask, t_dimension Idx>
                struct accumulateT
                {
                    using shape = dimension_t<T>;
                    using mask_shape = dimension_t<Tmask>;
                    using broad_casting_shape = shape_idx::broadcasting_shape_t<shape, mask_shape>;
                    using sel = shape_idx::map_linear_2_select_t<shape, Idx>;
                    using msel = shape_idx::broadcasting_correspondence_t<mask_shape, shape, sel>;
                    inline static constexpr auto result(const T &v, const Tmask &mask, const value_type_t<T> &initial)
                    {
                        return get<msel>(mask) ? BinaryOp{}(get<Idx>(v), accumulateT<T, BinaryOp, Tmask, Idx - 1>::result(v, mask, initial)) : accumulateT<T, BinaryOp, Tmask, Idx - 1>::result(v, mask, initial);
                    }
                };

                template <typename T, typename BinaryOp, typename Tmask>
                struct accumulateT<T, BinaryOp, Tmask, 0>
                {
                    using shape = dimension_t<T>;
                    inline static constexpr auto result(const T &v, const Tmask &mask, const value_type_t<T> &initial)
                    {
                        return get<0>(mask) ? BinaryOp{}(get<0>(v), initial) : initial;
                    }
                };

                template <typename T, typename I, typename R, template <typename> class BinaryOp, typename Tmask, size_t axis>
                struct accumulate_along_axisT
                {
                    using shape = dimension_t<T>;
                    using result_shape = dimension_t<R>;
                    using for_shape = std::conditional_t<axis == 0, shape_idx::shape<1>, shape_idx::nfront_t<shape, axis>>;
                    inline static constexpr void apply(const T &v, const Tmask &mask, R &r, const I &initial)
                    {
                        inplace_element_wise_op<functional::binary::assign>(r, initial);
                        if constexpr (std::is_same_v<Tmask, bool>)
                        {
                            if (mask)
                                utls::for_shape_i<for_shape>(
                                    [&](auto... i)
                                    {
                                        utls::for_range_i<shape_idx::nth_t<shape, axis>::value>(
                                            [&](auto j)
                                            {
                                                using slices = views::shape_slc::lranges_from_idx<shape, i..., j>;
                                                using rslices = views::shape_slc::lranges_from_idx<result_shape, i...>;
                                                auto cview_slc = cslice<slices>(v);
                                                auto result_slc = slice<rslices>(r);
                                                inplace_element_wise_op<BinaryOp>(result_slc, cview_slc);
                                            });
                                    });
                        }
                        else
                        {
                            utls::for_shape_i<for_shape>(
                                [&](auto... i)
                                {
                                    utls::for_range_i<shape_idx::nth_t<shape, axis>::value>(
                                        [&](auto j)
                                        {
                                            using slices = views::shape_slc::lranges_from_idx<shape, i..., j>;
                                            using mapping_shape = shape_idx::pop_nback_t<shape, shape::size() - sizeof...(i) - 1>;

                                            using rslices = views::shape_slc::lranges_from_idx<result_shape, i...>;

                                            using mask_shape = dimension_t<Tmask>;
                                            using padding_mask_shape = typename std::conditional_t<(shape::size() > mask_shape::size()), shape_idx::details::alignr_paddingT<shape, mask_shape>, dimension<Tmask>>::type;
                                            using mapping_mask_shape = shape_idx::pop_nback_t<padding_mask_shape, shape::size() - sizeof...(i) - 1>;
                                            using mask_select = shape_idx::broadcasting_correspondence_t<mapping_mask_shape, mapping_shape, shape_idx::select<i..., j>>;
                                            using mask_slice = views::shape_slc::lranges_from_select<padding_mask_shape, mask_select>;
                                            // std::cout << type_name<mapping_shape> << type_name<shape_idx::select<i..., j>>  << type_name<padding_mask_shape> << type_name<mapping_mask_shape> << type_name<mask_select> << std::endl;
                                            auto cview_slc = cslice<slices>(v);
                                            auto padding_mask = creshape<padding_mask_shape>(mask);
                                            auto mask_slc = cslice<mask_slice>(padding_mask);
                                            auto result_slc = slice<rslices>(r);
                                            inplace_element_wise_mop<BinaryOp>(result_slc, cview_slc, mask_slc);
                                        });
                                });
                        }
                    }
                };
            } // namespace details
#pragma region accumulate
            // template <template <typename> class BinaryOp, typename T>
            template <template <typename> class BinaryOp, typename T>
            _NODISCARD inline constexpr auto accumulate(const T &v, value_type_t<T> initial)
            {
                using Op = BinaryOp<value_type_t<T>>;
                using shape = dimension_t<T>;
                return details::accumulateT<T, Op, bool, shape_idx::prod_v<shape> - 1>::result(v, true, initial);
            }

            // template <template <typename> class BinaryOp, size_t axis, typename T, typename I>
            template <size_t axis, template <typename> class BinaryOp, bool keepdims, typename T, typename I>
            _NODISCARD inline constexpr auto accumulate(const T &v, const I &initial)
            {
                using result_shape = accumulate_result_shape_t<T, axis, keepdims>;
                using result_type = cpie::mpl::tensor<value_type_t<T>, result_shape>;
                result_type r;
                details::accumulate_along_axisT<T, I, result_type, BinaryOp, bool, axis>::apply(v, true, r, initial);
                return result_type{r};
            }

            template <size_t axis, template <typename> class BinaryOp, bool keepdims, typename T, typename Result, typename I>
                requires(std::is_same_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<Result>>)
            inline constexpr void Accumulate(const T &v, Result &r, const I &initial)
            {
                using result_shape = accumulate_result_shape_t<T, axis, keepdims>;
                details::accumulate_along_axisT<T, I, Result, BinaryOp, bool, axis>::apply(v, true, r, initial);
            }

            template <template <typename> class BinaryOp, typename T, typename Tmask>
                requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
            inline constexpr auto accumulate_m(const T &v, const Tmask &mask, value_type_t<T> initial)
            {
                using Op = BinaryOp<value_type_t<T>>;
                using shape = dimension_t<T>;
                return details::accumulateT<T, Op, Tmask, shape_idx::prod_v<shape> - 1>::result(v, mask, initial);
            }

            template <size_t axis, template <typename> class BinaryOp, bool keepdims, typename T, typename Tmask, typename I>
                requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
            inline constexpr auto accumulate_m(const T &v, const Tmask &mask, const I &initial)
            {
                using result_shape = accumulate_result_shape_t<T, axis, keepdims>;
                using result_type = cpie::mpl::tensor<value_type_t<T>, result_shape>;
                result_type r;
                details::accumulate_along_axisT<T, I, result_type, BinaryOp, Tmask, axis>::apply(v, mask, r, initial);
                return result_type{r};
            }

            template <size_t axis, template <typename> class BinaryOp, bool keepdims, typename T, typename Result, typename Tmask, typename I>
                requires(std::is_same_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<Result>> &&
                         shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
            inline constexpr void Accumulate_m(const T &v, Result &r, const Tmask &mask, const I &initial)
            {
                using result_shape = accumulate_result_shape_t<T, axis, keepdims>;
                details::accumulate_along_axisT<T, I, Result, BinaryOp, Tmask, axis>::apply(v, mask, r, initial);
            }
#pragma endregion // accumulate
#pragma region any
            template <typename T>
            inline constexpr bool any(const T &v)
            {
                return accumulate<std::logical_or>(v, false);
            };

            template <size_t axis, bool keepdims, typename T>
            _NODISCARD inline constexpr auto any(const T &v)
            {
                return accumulate<axis, std::logical_or, keepdims>(v, false);
            };

            template <size_t axis, bool keepdims, typename T, typename Result>
                requires(std::is_same_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<Result>>)
            inline constexpr void Any(const T &v, Result &r)
            {
                Accumulate<axis, std::logical_or, keepdims>(v, r, false);
            };

            template <typename T, typename Tmask>
            _NODISCARD inline constexpr auto any_m(const T &v, const Tmask &mask)
            {
                return accumulate_m<std::logical_or>(v, mask, false);
            }

            template <size_t axis, bool keepdims, typename T, typename Tmask>
            _NODISCARD inline constexpr auto any_m(const T &v, const Tmask &mask)
            {
                return accumulate_m<axis, std::logical_or, keepdims>(v, mask, false);
            }

            template <size_t axis, bool keepdims, typename T, typename Result, typename Tmask>
                requires(std::is_same_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<Result>>)
            inline constexpr void Any_m(const T &v, Result &r, const Tmask &mask)
            {
                return Accumulate_m<axis, std::logical_or, keepdims>(v, r, mask, false);
            }
#pragma endregion // any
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

            template <typename T, typename Tmask>
            _NODISCARD inline constexpr auto all_m(const T &v, const Tmask &mask)
            {
                return accumulate_m<std::logical_and>(v, mask, true);
            }

            template <size_t axis, bool keepdims, typename T, typename Tmask>
            _NODISCARD inline constexpr auto all_m(const T &v, const Tmask &mask)
            {
                return accumulate_m<axis, std::logical_and, keepdims>(v, mask, true);
            }

            template <size_t axis, bool keepdims, typename T, typename Result, typename Tmask>
                requires(std::is_same_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<Result>>)
            inline constexpr void All_m(const T &v, Result &r, const Tmask &mask)
            {
                return Accumulate_m<axis, std::logical_and, keepdims>(v, r, mask, true);
            }
#pragma endregion // all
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

            template <typename T, typename Tmask>
                requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
            _NODISCARD inline constexpr auto sum_m(const T &v, const Tmask &mask, value_type_t<T> initial)
            {
                return accumulate<std::plus>(v, mask, initial);
            }

            template <size_t axis, bool keepdims, typename T, typename Tmask, typename I>
                requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
            _NODISCARD inline constexpr auto sum_m(const T &v, const Tmask &mask, const I &initial)
            {
                return accumulate<axis, std::plus, keepdims>(v, mask, initial);
            }

            template <size_t axis, bool keepdims, typename T, typename Result, typename Tmask, typename I>
                requires(std::is_same_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<Result>> &&
                         shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
            inline constexpr void Sum_m(const T &v, Result &r, const Tmask &mask, const I &initial)
            {
                return Accumulate<axis, std::plus, keepdims>(v, r, mask, initial);
            }
#pragma endregion // sum
        } // namespace alg
    } // namespace mpl
} // namespace cpie