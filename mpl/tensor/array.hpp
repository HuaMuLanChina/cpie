#ifndef CPIE_MLP_TENSOR_ARRAY_HPP
#define CPIE_MLP_TENSOR_ARRAY_HPP

#ifdef MSVC_ONLY

#include <type_traits>
#include <iostream>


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

            template <concepts::Arr _T>
            struct repr<_T>;
        } // namespace traits
    } // namespace details
} // namespace cpie

#include "array.inl"
#endif//MSVC_ONLY

#endif//CPIE_MLP_TENSOR_ARRAY_HPP