#ifndef CPIE_MPL_OPERATION_LOGIC_ALL_HXX
#define CPIE_MPL_OPERATION_LOGIC_ALL_HXX

#include "mpl/common_defines.hxx"
#include "mpl/virtual_primary_template.hxx"
#include "mpl/algorithm/accumulate.hxx"
#include "mpl/core/shape.hxx"

namespace cpie::mpl::logic
{
    template <typename T, t_axis AXIS, bool keepdims = false>
    using all_result_shape_t = alg::accumulate_result_shape_t<T, AXIS, keepdims>;

    template <typename T>
    _NODISCARD inline constexpr bool all(const T &v);

    template <t_axis AXIS, bool keepdims = false, typename T>
    _NODISCARD inline constexpr auto all(const T &v);

    template <t_axis AXIS, bool keepdims = false, typename T, typename Result>
        requires(std::is_same_v<all_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>>)
    inline constexpr void All(const T &v, Result &r);

    template <typename T, concepts::PieMask Tmask>
    _NODISCARD inline constexpr auto all_m(const T &v, const Tmask &mask);

    template <t_axis AXIS, bool keepdims = false, typename T, concepts::PieMask Tmask>
    _NODISCARD inline constexpr auto all_m(const T &v, const Tmask &mask);

    template <t_axis AXIS, bool keepdims = false, typename T, typename Result, concepts::PieMask Tmask>
        requires(std::is_same_v<all_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>>)
    inline constexpr void All_m(const T &v, Result &r, const Tmask &mask);

} // namespace cpie::mpl::logic

#endif