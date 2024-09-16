#ifndef PIE_GEOMETRY_MLP_TENSOR_ARRAY_HPP
#define PIE_GEOMETRY_MLP_TENSOR_ARRAY_HPP

#include <type_traits>
#include <iostream>
#include "concept.hpp"
#include "shape.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace shape_idx
        {
            namespace details
            {
                template <typename T>
                struct shape_from_arrayT;
            } // namespace details

            template <typename T>
            using shape_from_array = typename details::shape_from_arrayT<T>::type;
        } // namespace shape

        namespace traits
        {
            template <concepts::Arr _T>
            struct dimension<_T>;

            template <concepts::Arr _T, t_dimension... K>
                requires(sizeof...(K) > 1) && (dimension_t<_T>::size() == sizeof...(K))
            struct access<_T, K...>;

            template <concepts::Arr _T, t_dimension K>
                requires(shape_idx::prod_v<dimension_t<_T>> > K)
            struct access<_T, K>;

            template <concepts::Arr _T>
            struct tag<_T>;

            template <concepts::Arr _T>
            struct data_type<_T>;

            template <concepts::Arr _T>
            struct coords_type<_T>;

            template <concepts::Arr _T>
            struct type_name<_T>;
        } // namespace traits

        // namespace views
        // {
        //     template <concepts::Arr _T>
        //     struct make_slice_view<_T>;

        //     template <concepts::Arr _T>
        //     struct make_const_slice_view<_T>;

        //     template <concepts::Arr _T>
        //     struct make_reshape_view<_T>;

        //     template <concepts::Arr _T>
        //     struct make_const_reshape_view<_T>;
        // } /*end views*/
    } // namespace details
} // namespace cpie

#include "array.inl"
#endif