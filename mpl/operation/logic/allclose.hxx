#ifndef CPIE_MPL_OPERATION_LOGIC_ALLCLOSE_HXX
#define CPIE_MPL_OPERATION_LOGIC_ALLCLOSE_HXX

#include "mpl/common_defines.hxx"
#include "mpl/virtual_primary_template.hxx"
#include "bools.hxx"

namespace cpie::mpl::logic
{
    template <typename T, t_axis AXIS, bool keepdims = false>
    using allclose_result_shape_t = alg::accumulate_result_shape_t<T, AXIS, keepdims>;

    template <typename Tconfig = isclose_config<>, typename T0, typename T1>
        requires(std::is_same_v<dimension_t<T0>, dimension_t<T1>>)
    _NODISCARD inline constexpr bool allclose(const T0 &v0, const T1 &v1);

    template <t_axis AXIS, typename Tconfig = isclose_config<>, bool keepdims = false, typename T0, typename T1>
        requires(std::is_same_v<dimension_t<T0>, dimension_t<T1>>)
    _NODISCARD inline constexpr auto allclose(const T0 &v0, const T1 &v1);

    template <t_axis AXIS, typename Tconfig = isclose_config<>, bool keepdims = false, typename T0, typename T1, typename Result>
        requires(std::is_same_v<allclose_result_shape_t<T0, AXIS, keepdims>, dimension_t<Result>> &&
                 std::is_same_v<dimension_t<T0>, dimension_t<T1>>)
    inline constexpr void Allclose(const T0 &v0, const T1 &v1, Result &r);

    template <typename Tconfig = isclose_config<>, typename T0, typename T1, concepts::PieMask Tmask>
        requires(std::is_same_v<dimension_t<T0>, dimension_t<T1>>)
    _NODISCARD inline constexpr auto allclose_m(const T0 &v0, const T1 &v1, const Tmask &mask);

    template <t_axis AXIS, typename Tconfig = isclose_config<>, bool keepdims = false, typename T0, typename T1, concepts::PieMask Tmask>
        requires(std::is_same_v<dimension_t<T0>, dimension_t<T1>>)
    _NODISCARD inline constexpr auto allclose_m(const T0 &v0, const T1 &v1, const Tmask &mask);

    template <t_axis AXIS, typename Tconfig = isclose_config<>, bool keepdims = false, typename T0, typename T1, typename Result, concepts::PieMask Tmask>
        requires(std::is_same_v<allclose_result_shape_t<T0, AXIS, keepdims>, dimension_t<Result>> &&
                 std::is_same_v<dimension_t<T0>, dimension_t<T1>>)
    inline constexpr void Allclose_m(const T0 &v0, const T1 &v1, Result &r, const Tmask &mask);

} // namespace cpie::mpl::logic

#endif