#ifndef CPIE_MPL_ALGRITHM_BROADCASTING_HXX
#define CPIE_MPL_ALGRITHM_BROADCASTING_HXX

#include "mpl/virtual_primary_template.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace alg
        {
            /*!
                \brief broadcasting
                \ingroup tensor
                \tparam BinaryOp
                \tparam T0
                \tparam T1
            */
            template <template <typename> class BinaryOp, concepts::PieTensorLike T0, concepts::PieTensorLike T1>
                requires(shape_idx::is_covered_v<dimension_t<T0>, dimension_t<T1>> && shape_idx::is_shape_broadcasting_v<dimension_t<T0>, dimension_t<T1>>)
            inline constexpr void inplace_shape_broadcasting_op(T0 &p, const T1 &v);

            template <template <typename> class BinaryOp, concepts::PieTensorLike T0, concepts::PieTensorLike T1, concepts::PieMask Tmask>
                requires(shape_idx::is_covered_v<dimension_t<T0>, dimension_t<T1>> &&
                         shape_idx::is_shape_broadcasting_v<dimension_t<T0>, dimension_t<T1>> &&
                         shape_idx::is_shape_broadcasting_v<dimension_t<T0>, dimension_t<Tmask>>)
            inline constexpr void inplace_shape_broadcasting_mop(T0 &p, const T1 &v, const Tmask &mask);
        } // namespace math
    }
} // namespace cpie

#endif