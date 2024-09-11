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
            struct dimension<_T>
            {
                using type = shape_idx::shape<1>;
            };

            template <concepts::Arithmetic _T, t_dimension... K>
            struct access<_T, K...>
            {
                static constexpr auto get(const _T &p)
                {
                    return p;
                }
                // scalar value no set only for reading
            };

            template <concepts::Arithmetic _T>
            struct tag<_T>
            {
                using type = tensor_tag;
            };

            template <concepts::Arithmetic _T>
            struct data_type<_T>
            {
                using type = _T;
            };

            template <concepts::Arithmetic _T>
            struct coords_type<_T>
            {
                using type = _T;
            };

        } // namespace traits

    } // namespace mpl
} // namespace cpie
#endif