#ifndef CPIE_MPL_OPERATION_MATH_MIN_HXX
#define CPIE_MPL_OPERATION_MATH_MIN_HXX

#include "mpl/common_defines.hxx"
#include "mpl/virtual_primary_template.hxx"
#include "mpl/core/shape.hxx"
#include "mpl/algorithm/accumulate.hxx"

namespace cpie::mpl::math
{
    template <typename T, t_axis AXIS, bool keepdims = false>
    using min_result_shape_t = alg::accumulate_result_shape_t<T, AXIS, keepdims>;

    template <typename T>
    _NODISCARD inline constexpr auto min(const T &v);

    template <typename T>
    _NODISCARD inline constexpr auto min(const T &v, value_type_t<T> initial);

    //---------------------------------------------------------------------------------------------

    template <t_axis AXIS, bool keepdims = false, typename T>
    _NODISCARD inline constexpr auto min(const T &v);

    template <t_axis AXIS, bool keepdims = false, typename T, typename I>
    _NODISCARD inline constexpr auto min(const T &v, const I &initial = I{});

    //---------------------------------------------------------------------------------------------

    template <t_axis AXIS, bool keepdims = false, typename T, typename Result>
        requires(std::is_same_v<min_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>>)
    inline constexpr void Min(const T &v, Result &r);

    template <t_axis AXIS, bool keepdims = false, typename T, typename Result, typename I>
        requires(std::is_same_v<min_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>>)
    inline constexpr void Min(const T &v, Result &r, const I &initial);

    //---------------------------------------------------------------------------------------------

    template <typename T, concepts::PieMask Tmask>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    _NODISCARD inline constexpr auto min_m(const T &v, const Tmask &mask);

    template <typename T, concepts::PieMask Tmask>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    _NODISCARD inline constexpr auto min_m(const T &v, const Tmask &mask, value_type_t<T> initial);

    //---------------------------------------------------------------------------------------------

    template <t_axis AXIS, bool keepdims = false, typename T, concepts::PieMask Tmask>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    _NODISCARD inline constexpr auto min_m(const T &v, const Tmask &mask);

    template <t_axis AXIS, bool keepdims = false, typename T, concepts::PieMask Tmask, typename I>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    _NODISCARD inline constexpr auto min_m(const T &v, const Tmask &mask, const I &initial);

    //---------------------------------------------------------------------------------------------

    template <t_axis AXIS, bool keepdims = false, typename T, typename Result, concepts::PieMask Tmask>
        requires(std::is_same_v<min_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    inline constexpr void Min_m(const T &v, Result &r, const Tmask &mask);

    template <t_axis AXIS, bool keepdims = false, typename T, typename Result, concepts::PieMask Tmask, typename I>
        requires(std::is_same_v<min_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    inline constexpr void Min_m(const T &v, Result &r, const Tmask &mask, const I &initial);
} // namespace cpie::mpl::math

#endif