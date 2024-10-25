#ifndef CPIE_MPL_ALGORITHM_ARGMAX_HXX
#define CPIE_MPL_ALGORITHM_ARGMAX_HXX
#include "mpl/common_defines.hpp"
#include "mpl/virtual_primary_template.hpp"
#include "mpl/shape.hpp"
#include "accumulate.hpp"

namespace cpie::mpl::alg
{
    template <typename T, size_t axis, bool keepdims = false>
    using argmax_result_shape_t = accumulate_result_shape_t<T, axis, keepdims>;

    template <typename T>
    _NODISCARD inline constexpr auto argmax(const T &v);

    template <size_t axis, bool keepdims = false, typename T>
    _NODISCARD inline constexpr auto argmax(const T &v);

    template <size_t axis, bool keepdims = false, typename T, typename Result, typename I = float>
        requires(std::is_same_v<argmax_result_shape_t<T, axis, keepdims>, dimension_t<Result>>)
    inline constexpr void argmax(const T &v, Result &r, const I &initial = I{});

    template <typename T, typename Tmask>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    _NODISCARD inline constexpr auto argmax_m(const T &v, const Tmask &mask);

    template <size_t axis, bool keepdims = false, typename T, typename Tmask, typename I = float>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    _NODISCARD inline constexpr auto argmax_m(const T &v, const Tmask &mask, const I &initial = I{});

    template <size_t axis, bool keepdims = false, typename T, typename Result, typename Tmask, typename I = float>
        requires(std::is_same_v<argmax_result_shape_t<T, axis, keepdims>, dimension_t<Result>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    inline constexpr void Argmax_m(const T &v, Result &r, const Tmask &mask, const I &initial = I{});
} // namespace cpie::mpl::alg

#endif // CPIE_MPL_ALGORITHM_ARGMAX_HXX