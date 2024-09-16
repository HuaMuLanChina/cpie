#ifndef PIE_GEOMETRY_MLP_TENSOR_NUMERIC_SCALAR_VALUE_HPP
#define PIE_GEOMETRY_MLP_TENSOR_NUMERIC_SCALAR_VALUE_HPP

#include "concept.hpp"
#include "shape.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace traits
        {
            template <concepts::Arithmetic _T>
            struct dimension<_T>;

            template <concepts::Arithmetic _T, t_dimension... K>
            struct access<_T, K...>;

            template <concepts::Arithmetic _T>
            struct tag<_T>;

            template <concepts::Arithmetic _T>
            struct data_type<_T>;

            template <concepts::Arithmetic _T>
            struct coords_type<_T>;

            template <concepts::Arithmetic _T>
            struct repr<_T>;
        } // namespace traits

    } // namespace mpl
} // namespace cpie

#include "numeric_scalar_value.inl"

#endif