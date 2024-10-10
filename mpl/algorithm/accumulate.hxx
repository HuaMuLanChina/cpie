#ifndef CPIE_MPL_ALGORITHM_ACCUMULATE_HXX
#define CPIE_MPL_ALGORITHM_ACCUMULATE_HXX

#include "mpl/mpl_common_defines.hpp"
#include "mpl/virtual_primary_template.hpp"
#include "mpl/shape.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace alg
        {
            namespace details
            {
                template <typename T, size_t axis>
                struct accumulate_result_shapeT;
            } // namespace details

            template <typename T, size_t axis>
            using accumulate_result_shape_t = details::accumulate_result_shapeT<T, axis>::type;

            template <template <typename> class BinaryOp, typename T>
            _NODISCARD inline constexpr auto accumulate(const T &v, coords_type_t<T> initial = 0);

            template <template <typename> class BinaryOp, size_t axis, typename T, typename I = float>
            _NODISCARD inline constexpr auto accumulate(const T &v, const I &initial = I{});

            template <template <typename> class BinaryOp, size_t axis, typename T, typename Result, typename I = float>
                requires(std::is_same_v<accumulate_result_shape_t<T, axis>, dimension_t<Result>>)
            inline constexpr void Accumulate(const T &v, Result &r, const I &initial = I{});

            template <template <typename> class BinaryOp, typename T, typename Tmask>
                requires(shape_idx::is_covered_v<dimension_t<T>, dimension_t<Tmask>> && shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
            _NODISCARD inline constexpr auto accumulate_m(const T &v, const Tmask &mask, coords_type_t<T> initial = 0);

            template <template <typename> class BinaryOp, size_t axis, typename T, typename Tmask, typename I = float>
                requires(shape_idx::is_covered_v<dimension_t<T>, dimension_t<Tmask>> &&
                         shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
            _NODISCARD inline constexpr auto accumulate_m(const T &v, const Tmask &mask, const I &initial = I{});

            template <template <typename> class BinaryOp, size_t axis, typename T, typename Tmask, typename Result, typename I = float>
                requires(std::is_same_v<accumulate_result_shape_t<T, axis>, dimension_t<Result>> &&
                         shape_idx::is_covered_v<dimension_t<T>, dimension_t<Tmask>> &&
                         shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
            inline constexpr void Accumulate_m(const T &v, const Tmask &mask, Result &r, const I &initial = I{});
        }
    }
}

#endif