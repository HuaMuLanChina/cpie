#ifndef CPIE_MPL_ALGORITHM_SUM_HXX
#define CPIE_MPL_ALGORITHM_SUM_HXX

#include "mpl/common_defines.hpp"
#include "mpl/virtual_primary_template.hpp"
#include "mpl/shape.hpp"
#include "accumulate.hpp"

namespace cpie::mpl::alg
{
    template <typename T>
    _NODISCARD inline constexpr auto sum(const T &v, value_type_t<T> initial = 0);

    template <t_axis AXIS, bool keepdims = false, typename T, typename I = float>
    _NODISCARD inline constexpr auto sum(const T &v, const I &initial = I{});

    template <t_axis AXIS, bool keepdims = false, typename T, typename Result, typename I = float>
        requires(std::is_same_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>>)
    inline constexpr void Sum(const T &v, Result &r, const I &initial = I{});

    template <typename T, concepts::PieMask Tmask>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    _NODISCARD inline constexpr auto sum_m(const T &v, const Tmask &mask, value_type_t<T> initial = 0);

    template <t_axis AXIS, bool keepdims = false, typename T, concepts::PieMask Tmask, typename I = float>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    _NODISCARD inline constexpr auto sum_m(const T &v, const Tmask &mask, const I &initial = I{});

    template <t_axis AXIS, bool keepdims = false, typename T, typename Result, concepts::PieMask Tmask, typename I = float>
        requires(std::is_same_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    inline constexpr void Sum_m(const T &v, Result &r, const Tmask &mask, const I &initial = I{});
} // namespace cpie::mpl::alg

#endif // CPIE_MPL_ALGORITHM_SUM_HXX