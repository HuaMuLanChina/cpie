#ifndef PIE_GEOMETRY_MPL_MATH_TENSOR_BROADCASTING_HPP
#define PIE_GEOMETRY_MPL_MATH_TENSOR_BROADCASTING_HPP

#include "mpl/virtual_primary_template.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace alg
        {
            /*!
                \brief broadcasting <M,N,X> into <...,M,N,X>    \n<M,1,X> into <...,M,N,X> not support yet
                \ingroup tensor
                \tparam BinaryPred 
                \tparam T0
                \tparam T1
            */
            template <template <typename> class BinaryPred, typename T0, typename T1>
            inline constexpr void inplace_shape_broadcasting_op(T0 &p, const T1 &v);
        } // namespace math
    }
} // namespace cpie

#include "broadcasting.inl"

#endif