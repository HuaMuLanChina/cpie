#ifndef CPIE_MPL_OPERATION_ARG_ARGMAX_HXX
#define CPIE_MPL_OPERATION_ARG_ARGMAX_HXX
#include "mpl/common_defines.hxx"
#include "mpl/virtual_primary_template.hxx"
#include "mpl/core/shape.hxx"
#include "mpl/algorithm/accumulate.hxx"

namespace cpie::mpl::arg
{
    template <typename T, t_axis AXIS, bool keepdims = false>
    using argmax_result_shape_t = alg::accumulate_result_shape_t<T, AXIS, keepdims>;

    template <typename T>
    _NODISCARD inline constexpr auto argmax(const T &v);

    template <t_axis AXIS, bool keepdims = false, typename T>
    _NODISCARD inline constexpr auto argmax(const T &v);

    template <t_axis AXIS, bool keepdims = false, typename T, typename Result>
        requires(std::is_same_v<argmax_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>>)
    inline constexpr void Argmax(const T &v, Result &r);

    template <typename T, concepts::PieMask Tmask>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    _NODISCARD inline constexpr auto argmax_m(const T &v, const Tmask &mask);

    template <t_axis AXIS, bool keepdims = false, typename T, concepts::PieMask Tmask>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    _NODISCARD inline constexpr auto argmax_m(const T &v, const Tmask &mask);

    template <t_axis AXIS, bool keepdims = false, typename T, typename Result, concepts::PieMask Tmask>
        requires(std::is_same_v<argmax_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    inline constexpr void Argmax_m(const T &v, Result &r, const Tmask &mask);

    template <typename T>
    _NODISCARD inline constexpr auto argmin(const T &v);

    template <t_axis AXIS, bool keepdims = false, typename T>
    _NODISCARD inline constexpr auto argmin(const T &v);

    template <t_axis AXIS, bool keepdims = false, typename T, typename Result>
        requires(std::is_same_v<argmax_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>>)
    inline constexpr void Argmin(const T &v, Result &r);

    template <typename T, concepts::PieMask Tmask>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    _NODISCARD inline constexpr auto argmin_m(const T &v, const Tmask &mask);

    template <t_axis AXIS, bool keepdims = false, typename T, concepts::PieMask Tmask>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    _NODISCARD inline constexpr auto argmin_m(const T &v, const Tmask &mask);

    template <t_axis AXIS, bool keepdims = false, typename T, typename Result, concepts::PieMask Tmask>
        requires(std::is_same_v<argmax_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    inline constexpr void Argmin_m(const T &v, Result &r, const Tmask &mask);
} // namespace cpie::mpl::alg

#endif // CPIE_MPL_OPERATION_ARG_ARGMAX_HXX