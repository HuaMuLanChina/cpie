#include "mpl/mpl_common_defines.hpp"
#include "mpl/tensor/tensor.hxx"
#include "mpl/shape.hpp"
#include "mpl/utls/for_range_i.hxx"
#include "mpl/utls/for_shape_i.hpp"
#include "mpl/algorithm/element_wise.hpp"
#include "mpl/functional/binary/functional_op.hpp"
#include "mpl/slice.hpp"
#include "mpl/views.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace alg
        {
            namespace details
            {
                template <typename T, size_t axis>
                struct accumulate_result_shapeT
                {
                    using type = shape_idx::remove_nth_t<dimension_t<T>, axis>;
                };

                template <typename T, typename BinaryOp, typename Tmask, t_dimension Idx>
                struct accumulateT
                {
                    using shape = dimension_t<T>;
                    using mask_shape = dimension_t<Tmask>;
                    using broad_casting_shape = shape_idx::broadcasting_shape_t<shape, mask_shape>;
                    using sel = shape_idx::map_linear_2_select_t<shape, Idx>;
                    using msel = shape_idx::broadcasting_correspondence_t<mask_shape, shape, sel>;
                    inline static constexpr auto result(const T &v, const Tmask &mask, const coords_type_t<T> &initial)
                    {
                        return get<msel>(mask) ? BinaryOp{}(get<Idx>(v), accumulateT<T, BinaryOp, Tmask, Idx - 1>::result(v, mask, initial)) : accumulateT<T, BinaryOp, Tmask, Idx - 1>::result(v, mask, initial);
                    }
                };

                template <typename T, typename BinaryOp, typename Tmask>
                struct accumulateT<T, BinaryOp, Tmask, 0>
                {
                    using shape = dimension_t<T>;
                    inline static constexpr auto result(const T &v, const Tmask &mask, const coords_type_t<T> &initial)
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
                                            using rslices = views::shape_slc::lranges_from_idx<result_shape, i...>;
                                            auto cview_slc = cslice<slices>(v);
                                            auto result_slc = slice<rslices>(r);
                                            inplace_element_wise_op<BinaryOp>(result_slc, cview_slc);
                                        });
                                });
                        }
                    }
                };
            } // namespace details

            template <template <typename> class BinaryOp, typename T>
            _NODISCARD inline constexpr auto accumulate(const T &v, coords_type_t<T> initial)
            {
                using Op = BinaryOp<coords_type_t<T>>;
                using shape = dimension_t<T>;
                return details::accumulateT<T, Op, bool, shape_idx::prod_v<shape> - 1>::result(v, true, initial);
            }

            template <template <typename> class BinaryOp, size_t axis, typename T, typename I>
            _NODISCARD inline constexpr auto accumulate(const T &v, const I &initial)
            {
                using result_shape = accumulate_result_shape_t<T, axis>;
                using result_type = cpie::mpl::tensor<coords_type_t<T>, result_shape, coords_sys_t<T>>;
                result_type r;
                details::accumulate_along_axisT<T, I, result_type, BinaryOp, bool, axis>::apply(v, true, r, initial);
                return result_type{r};
            }

            template <template <typename> class BinaryOp, size_t axis, typename T, typename Result, typename I>
                requires(std::is_same_v<accumulate_result_shape_t<T, axis>, dimension_t<Result>>)
            inline constexpr void Accumulate(const T &v, Result &r, const I &initial)
            {
                using result_shape = accumulate_result_shape_t<T, axis>;
                details::accumulate_along_axisT<T, I, Result, BinaryOp, bool, axis>::apply(v, true, r, initial);
            }

            template <template <typename> class BinaryOp, typename T, typename Tmask>
                requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
            inline constexpr auto accumulate_m(const T &v, const Tmask &mask, coords_type_t<T> initial)
            {
                using Op = BinaryOp<coords_type_t<T>>;
                using shape = dimension_t<T>;
                return details::accumulateT<T, Op, Tmask, shape_idx::prod_v<shape> - 1>::result(v, mask, initial);
            }

            template <template <typename> class BinaryOp, size_t axis, typename T, typename Tmask, typename I>
                requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
            inline constexpr auto accumulate_m(const T &v, const Tmask &mask, const I &initial)
            {
                using result_shape = accumulate_result_shape_t<T, axis>;
                using result_type = cpie::mpl::tensor<coords_type_t<T>, result_shape, coords_sys_t<T>>;
                result_type r;
                details::accumulate_along_axisT<T, I, result_type, BinaryOp, Tmask, axis>::apply(v, mask, r, initial);
                return result_type{r};
            }

            template <template <typename> class BinaryOp, size_t axis, typename T, typename Tmask, typename Result, typename I>
                requires(std::is_same_v<accumulate_result_shape_t<T, axis>, dimension_t<Result>> &&
                         shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
            inline constexpr void Accumulate_m(const T &v, const Tmask &mask, Result &r, const I &initial)
            {
                using result_shape = accumulate_result_shape_t<T, axis>;
                details::accumulate_along_axisT<T, I, Result, BinaryOp, Tmask, axis>::apply(v, mask, r, initial);
            }
        }
    }
}