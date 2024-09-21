#ifndef CPIE_MPL_MATH_LINALG_NORMALIZE_HXX
#define CPIE_MPL_MATH_LINALG_NORMALIZE_HXX

#include "mpl/mpl_common_defines.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace math
        {
            namespace linalg
            {
                template <typename T, t_dimension axis=0>
                inline constexpr void norm(T &v);
            } // namespace linalg
        }
    }
}

#endif//CPIE_MPL_MATH_LINALG_NORMALIZE_HXX