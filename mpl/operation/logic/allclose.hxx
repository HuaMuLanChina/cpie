#ifndef CPIE_MPL_OPERATION_LOGIC_ALLCLOSE_HXX
#define CPIE_MPL_OPERATION_LOGIC_ALLCLOSE_HXX

#include "mpl/common_defines.hpp"
#include "mpl/virtual_primary_template.hpp"
#include "mpl/algorithm/accumulate.hxx"
#include "mpl/shape.hxx"
#include "bools.hxx"

namespace cpie::mpl::logic
{
    template <typename T, t_axis AXIS, bool keepdims = false>
    using allclose_result_shape_t = alg::accumulate_result_shape_t<T, AXIS, keepdims>;

    template <typename Tconfig = isclose_config<>, typename T>
    _NODISCARD inline constexpr bool allclose(const T &v0, const T &v1);

    template <t_axis AXIS, typename Tconfig = isclose_config<>, bool keepdims = false, typename T>
    _NODISCARD inline constexpr auto allclose(const T &v0, const T &v1);

    template <t_axis AXIS, typename Tconfig = isclose_config<>, bool keepdims = false, typename T, typename Result>
        requires(std::is_same_v<allclose_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>>)
    inline constexpr void Allclose(const T &v0, const T &v1, Result &r);

    template <typename Tconfig = isclose_config<>, typename T, concepts::PieMask Tmask>
    _NODISCARD inline constexpr auto allclose_m(const T &v0, const T &v1, const Tmask &mask);

    template <t_axis AXIS, typename Tconfig = isclose_config<>, bool keepdims = false, typename T, concepts::PieMask Tmask>
    _NODISCARD inline constexpr auto allclose_m(const T &v0, const T &v1, const Tmask &mask);

    template <t_axis AXIS, typename Tconfig = isclose_config<>, bool keepdims = false, typename T, typename Result, concepts::PieMask Tmask>
        requires(std::is_same_v<allclose_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>>)
    inline constexpr void Allclose_m(const T &v0, const T &v1, Result &r, const Tmask &mask);

} // namespace cpie::mpl::logic

#endif