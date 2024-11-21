
#include <type_traits>
#include "mpl/core/shape.hpp"
#include "mpl/core/idx_sequence.hpp"
#include "mpl/utls/for_broadcasting_i.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace alg
        {
            template <concepts::PieTensorLike T0, concepts::PieTensorLike T1, typename BinaryOp>
                requires(shape_idx::is_covered_v<dimension_t<T0>, dimension_t<T1>> && shape_idx::is_shape_broadcasting_v<dimension_t<T0>, dimension_t<T1>>)
            inline constexpr void inplace_shape_broadcasting_op(T0 &p, const T1 &v, BinaryOp bop)
            {
                utls::for_broadcasting_i<dimension_t<T0>, dimension_t<T1>, compute_order::any>(
                    [&](auto... i)
                    {
                        return [&, i...](auto... j)
                        {
                            set<i...>(p, bop(get<i...>(p), get<j...>(v)));
                        };
                    });
            }

            template <template <typename> class BinaryOp, concepts::PieTensorLike T0, concepts::PieTensorLike T1>
                requires(shape_idx::is_covered_v<dimension_t<T0>, dimension_t<T1>> && shape_idx::is_shape_broadcasting_v<dimension_t<T0>, dimension_t<T1>>)
            inline constexpr void inplace_shape_broadcasting_op(T0 &p, const T1 &v)
            {
                using compute_type = std::common_type_t<value_type_t<T0>, value_type_t<T1>>;
                using bop = BinaryOp<compute_type>;
                inplace_shape_broadcasting_op(p, v, bop{});
            }

            template <concepts::PieTensorLike T0, concepts::PieTensorLike T1, concepts::PieMask Tmask, typename BinaryOp>
                requires(shape_idx::is_covered_v<dimension_t<T0>, dimension_t<T1>> &&
                         shape_idx::is_shape_broadcasting_v<dimension_t<T0>, dimension_t<T1>> &&
                         shape_idx::is_shape_broadcasting_v<dimension_t<T0>, dimension_t<Tmask>>)
            inline constexpr void inplace_shape_broadcasting_mop(T0 &p, const T1 &v, const Tmask &mask, BinaryOp bop)
            {
                using shape = dimension_t<T0>;
                using mask_shape = dimension_t<Tmask>;
                utls::for_broadcasting_i<dimension_t<T0>, dimension_t<T1>, compute_order::any>(
                    [&](auto... i)
                    {
                        return [&, i...](auto... j)
                        {
                            using msel = shape_idx::broadcasting_correspondence_t<mask_shape, shape, shape_idx::select<i...>>;
                            if (get<msel>(mask))
                                set<i...>(p, bop(get<i...>(p), get<j...>(v)));
                        };
                    });
            }

            template <template <typename> class BinaryOp, concepts::PieTensorLike T0, concepts::PieTensorLike T1, concepts::PieMask Tmask>
                requires(shape_idx::is_covered_v<dimension_t<T0>, dimension_t<T1>> &&
                         shape_idx::is_shape_broadcasting_v<dimension_t<T0>, dimension_t<T1>> &&
                         shape_idx::is_shape_broadcasting_v<dimension_t<T0>, dimension_t<Tmask>>)
            inline constexpr void inplace_shape_broadcasting_mop(T0 &p, const T1 &v, const Tmask &mask)
            {
                using compute_type = std::common_type_t<value_type_t<T0>, value_type_t<T1>>;
                using bop = BinaryOp<compute_type>;
                inplace_shape_broadcasting_mop(p, v, mask, bop{});
            }
        } // namespace math
    }
} // namespace cpie