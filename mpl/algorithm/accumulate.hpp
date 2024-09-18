#ifndef CPIE_MPL_ALGORITHM_ACCUMULATE_HPP
#define CPIE_MPL_ALGORITHM_ACCUMULATE_HPP

#include "mpl/mpl_common_defines.hpp"
#include "mpl/virtual_primary_template.hpp"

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

            template <template <typename> class BinaryPred, typename T>
            _NODISCARD inline constexpr auto accumulate(const T &v, coords_type_t<T> initial = 0);

            template <template <typename> class BinaryPred, size_t axis, typename T, typename I = float>
            _NODISCARD inline constexpr auto accumulate(const T &v, const I &initial = I{});

            template <template <typename> class BinaryPred, size_t axis, typename T, typename Result, typename I = float>
            requires(std::is_same_v<accumulate_result_shape_t<T,axis>, dimension_t<Result>>)
            inline constexpr void Accumulate(const T &v, Result &r, const I &initial = I{});
            
        }
    }
}

#include "accumulate.inl"
#endif