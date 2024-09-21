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

                template <typename T, typename BinaryPred, t_dimension Idx>
                struct accumulateT
                {
                    using shape = dimension_t<T>;
                    inline static constexpr auto result(const T &v, const coords_type_t<T> &initial)
                    {
                        return BinaryPred{}(get<Idx>(v), accumulateT<T, BinaryPred, Idx - 1>::result(v, initial));
                    }
                };

                template <typename T, typename BinaryPred>
                struct accumulateT<T, BinaryPred, 0>
                {
                    using shape = dimension_t<T>;
                    inline static constexpr auto result(const T &v, const coords_type_t<T> &initial)
                    {
                        return BinaryPred{}(get<0>(v), initial);
                    }
                };

                template <typename T, typename I, typename R, template <typename> class BinaryPred, size_t axis>
                struct accumulate_along_axisT
                {
                    using shape = dimension_t<T>;
                    using result_shape = dimension_t<R>;
                    using for_shape = std::conditional_t<axis == 0, shape_idx::shape<1>, shape_idx::nfront_t<shape, axis>>;
                    inline static constexpr void apply(const T &v, R &r, const I &initial)
                    {
                        inplace_element_wise_op<functional::binary::assign>(r, initial);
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
                                        inplace_element_wise_op<BinaryPred>(result_slc, cview_slc);
                                    });
                            });
                    }
                };
            } // namespace details

            

            template <template <typename> class BinaryPred, typename T>
            inline constexpr auto accumulate(const T &v, coords_type_t<T> initial)
            {
                using Pred = BinaryPred<coords_type_t<T>>;
                using shape = dimension_t<T>;
                return details::accumulateT<T, Pred, shape_idx::prod_v<shape> - 1>::result(v, initial);
            }

            template <template <typename> class BinaryPred, size_t axis, typename T, typename I>
            inline constexpr auto accumulate(const T &v, const I &initial)
            {
                // using shape = dimension_t<T>;
                // using result_shape = shape_idx::remove_nth_t<shape, axis>;
                using result_shape = accumulate_result_shape_t<T,axis>;
                using result_type = cpie::mpl::tensor<coords_type_t<T>, result_shape, coords_sys_t<T>>;
                result_type r;
                details::accumulate_along_axisT<T, I, result_type, BinaryPred, axis>::apply(v, r, initial);
                return result_type{r};
            }

            template <template <typename> class BinaryPred, size_t axis, typename T, typename Result, typename I>
            requires(std::is_same_v<accumulate_result_shape_t<T,axis>, dimension_t<Result>>)
            inline constexpr void Accumulate(const T &v, Result &r, const I &initial)
            {
                // using shape = dimension_t<T>;
                // using result_shape = shape_idx::remove_nth_t<shape, axis>;
                using result_shape = accumulate_result_shape_t<T,axis>;
                // using result_type = tensor<coords_type_t<T>, result_shape, coords_sys_t<T>>;
                details::accumulate_along_axisT<T, I, Result, BinaryPred, axis>::apply(v, r, initial);
            }
        }
    }
}