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
            // TODO:: any all sum....
            namespace details
            {
                template <typename T, size_t axis, bool keepdims = false>
                struct accumulate_result_shapeT;
            } // namespace details

            template <typename T, size_t axis, bool keepdims = false>
            using accumulate_result_shape_t = details::accumulate_result_shapeT<T, axis, keepdims>::type;

            template <template <typename> class BinaryOp, typename T>
            _NODISCARD inline constexpr auto accumulate(const T &v, value_type_t<T> initial = 0);

            template <size_t axis, template <typename> class BinaryOp, bool keepdims = false, typename T, typename I = float>
            _NODISCARD inline constexpr auto accumulate(const T &v, const I &initial = I{});

            template <size_t axis, template <typename> class BinaryOp, bool keepdims = false, typename T, typename Result, typename I = float>
                requires(std::is_same_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<Result>>)
            inline constexpr void Accumulate(const T &v, Result &r, const I &initial = I{});

            template <template <typename> class BinaryOp, typename T, typename Tmask>
                requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
            _NODISCARD inline constexpr auto accumulate_m(const T &v, const Tmask &mask, value_type_t<T> initial = 0);

            template <size_t axis, template <typename> class BinaryOp, bool keepdims = false, typename T, typename Tmask, typename I = float>
                requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
            _NODISCARD inline constexpr auto accumulate_m(const T &v, const Tmask &mask, const I &initial = I{});

            template <size_t axis, template <typename> class BinaryOp, bool keepdims = false, typename T, typename Result, typename Tmask, typename I = float>
                requires(std::is_same_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<Result>> &&
                         shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
            inline constexpr void Accumulate_m(const T &v, Result &r, const Tmask &mask, const I &initial = I{});

            template <typename T>
            _NODISCARD inline constexpr bool any(const T &v);

            template <size_t axis, bool keepdims = false, typename T>
            _NODISCARD inline constexpr auto any(const T &v);

            template <size_t axis, bool keepdims = false, typename T, typename Result>
                requires(std::is_same_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<Result>>)
            inline constexpr void Any(const T &v, Result &r);

            template <typename T, typename Tmask>
            _NODISCARD inline constexpr auto any_m(const T &v, const Tmask &mask);

            template <size_t axis, bool keepdims = false, typename T, typename Tmask>
            _NODISCARD inline constexpr auto any_m(const T &v, const Tmask &mask);

            template <size_t axis, bool keepdims = false, typename T, typename Result, typename Tmask>
                requires(std::is_same_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<Result>>)
            inline constexpr void Any_m(const T &v, Result &r, const Tmask &mask);

            template <typename T>
            _NODISCARD inline constexpr bool all(const T &v);

            template <size_t axis, bool keepdims = false, typename T>
            _NODISCARD inline constexpr auto all(const T &v);

            template <size_t axis, bool keepdims = false, typename T, typename Result>
                requires(std::is_same_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<Result>>)
            inline constexpr void All(const T &v, Result &r);

            template <typename T, typename Tmask>
            _NODISCARD inline constexpr auto all_m(const T &v, const Tmask &mask);

            template <size_t axis, bool keepdims = false, typename T, typename Tmask>
            _NODISCARD inline constexpr auto all_m(const T &v, const Tmask &mask);

            template <size_t axis, bool keepdims = false, typename T, typename Result, typename Tmask>
                requires(std::is_same_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<Result>>)
            inline constexpr void All_m(const T &v, Result &r, const Tmask &mask);

            template <typename T>
            _NODISCARD inline constexpr auto sum(const T &v, value_type_t<T> initial = 0);

            template <size_t axis, bool keepdims = false, typename T, typename I = float>
            _NODISCARD inline constexpr auto sum(const T &v, const I &initial = I{});

            template <size_t axis, bool keepdims = false, typename T, typename Result, typename I = float>
                requires(std::is_same_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<Result>>)
            inline constexpr void Sum(const T &v, Result &r, const I &initial = I{});

            template <typename T, typename Tmask>
                requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
            _NODISCARD inline constexpr auto sum_m(const T &v, const Tmask &mask, value_type_t<T> initial = 0);

            template <size_t axis, bool keepdims = false, typename T, typename Tmask, typename I = float>
                requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
            _NODISCARD inline constexpr auto sum_m(const T &v, const Tmask &mask, const I &initial = I{});

            template <size_t axis, bool keepdims = false, typename T, typename Result, typename Tmask, typename I = float>
                requires(std::is_same_v<accumulate_result_shape_t<T, axis, keepdims>, dimension_t<Result>> &&
                         shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
            inline constexpr void Sum_m(const T &v, Result &r, const Tmask &mask, const I &initial = I{});
        }
    }
}

#endif