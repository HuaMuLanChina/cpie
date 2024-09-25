
#include <type_traits>
#include "mpl/shape.hpp"
#include "mpl/idx_sequence.hpp"
#include "mpl/utls/for_broadcasting_i.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace alg
        {
            template <template <typename> class BinaryPred, typename T0, typename T1>
                requires(shape_idx::is_covered_v<dimension_t<T0>, dimension_t<T1>> && shape_idx::is_shape_broadcasting_v<dimension_t<T0>, dimension_t<T1>>)
            inline constexpr void inplace_shape_broadcasting_op(T0 &p, const T1 &v)
            {
                using compute_type = std::common_type_t<coords_type_t<T0>, coords_type_t<T1>>;
                using pred = BinaryPred<compute_type>;
                utls::for_broadcasting_i<dimension_t<T0>, dimension_t<T1>>(
                    [&](auto... i)
                    {
                        return [&](auto... j)
                        {
                            set<i...>(p, pred{}(get<i...>(p), get<j...>(v)));
                        };
                    }
                );
            };
        } // namespace math
    }
} // namespace cpie