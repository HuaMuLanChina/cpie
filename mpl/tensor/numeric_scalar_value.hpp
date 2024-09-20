#ifndef CPIE_MLP_TENSOR_NUMERIC_SCALAR_VALUE_HPP
#define CPIE_MLP_TENSOR_NUMERIC_SCALAR_VALUE_HPP

#ifdef MSVC_ONLY

#include "mpl/concept.hpp"
#include "mpl/shape.hpp"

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

#endif // MSVC_ONLY
#endif // CPIE_MLP_TENSOR_NUMERIC_SCALAR_VALUE_HPP