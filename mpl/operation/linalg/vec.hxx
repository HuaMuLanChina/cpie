#ifndef CPIE_MPL_OPERATION_LINALG_VEC_HXX
#define CPIE_MPL_OPERATION_LINALG_VEC_HXX

#include "mpl/virtual_primary_template.hpp"
#include "mpl/shape.hpp"
#include "mpl/tensor/vec.hpp"

namespace cpie::mpl::linalg
{
    template <concepts::PieVec T0, concepts::PieVec T1>
    auto dot(const T0 &t0, const T1 &t1);

    template <concepts::PieVec T0, concepts::PieVec T1>
    auto cross(const T0 &t0, const T1 &t1);
} // namespace cpie

#endif