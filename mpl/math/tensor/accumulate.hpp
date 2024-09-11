#ifndef PIE_GEOMETRY_MPL_MATH_TENSOR_ACCUMULATE_HPP
#define PIE_GEOMETRY_MPL_MATH_TENSOR_ACCUMULATE_HPP

// #include <functional>
#include "mpl/utls/for_range_i.hpp"
#include "mpl/mpl_common_defines.hpp"
#include "mpl/virtual_primary_template.hpp"
#include "mpl/shape.hpp"
#include "mpl/tensor.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace math
        {
            namespace details
            {

                template <typename T, typename BinaryPred, t_dimension Idx>
                struct accumulateT
                {
                    using shape = dimension_t<T>;
                    inline static constexpr auto result(const T &v, const coords_type_t<T> &zero)
                    {
                        return BinaryPred{}(get<Idx>(v), accumulateT<T, BinaryPred, Idx - 1>::result(v, zero));
                    }
                };

                template <typename T, typename BinaryPred>
                struct accumulateT<T, BinaryPred, 0>
                {
                    using shape = dimension_t<T>;
                    inline static constexpr auto result(const T &v, const coords_type_t<T> &zero)
                    {
                        return BinaryPred{}(get<0>(v), zero);
                    }
                };

                template <typename T, typename I, typename R, typename BinaryPred, size_t axis, typename Select>
                struct accumulate_along_axisT
                {
                    using shape = dimension_t<T>;
                    inline static constexpr void apply(const R &r, const T &v, const I &zero)
                    {
                    }
                };
            } // namespace details

            template <template <typename> class BinaryPred, typename T>
            inline constexpr auto accumulate(const T &v, coords_type_t<T> zero = 0)
            {
                using Pred = BinaryPred<coords_type_t<T>>;
                using shape = dimension_t<T>;
                return details::accumulateT<T, Pred, shape_idx::prod_v<shape> - 1>::result(v, zero);
            }

            template <template <typename> class BinaryPred, size_t axis, typename T, typename I>
            inline constexpr auto accumulate(const T &v, const I &zero)
            {
                using shape = dimension_t<T>;
                using result_shape = shape_idx::remove_nth_t<shape, axis>;
                using result_type = tensor<coords_type_t<T>, result_shape, coords_sys_t<T>>;
            }
        }
    }
}
#endif