#ifndef CPIE_MLP_TENSOR_ARRAY_HXX
#define CPIE_MLP_TENSOR_ARRAY_HXX

#include <type_traits>
#include <iostream>

#define TRAITS_DECLARE(X)              \
    template <typename _Arr, size_t N> \
    struct X<_Arr[N]>;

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

#ifdef MSVC_ONLY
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
#else
        namespace traits
        {
            TRAITS_DECLARE(contiguous)
            TRAITS_DECLARE(view)
            TRAITS_DECLARE(const_view)
            TRAITS_DECLARE(dimension)
            TRAITS_DECLARE(tag)
            TRAITS_DECLARE(data_type)
            TRAITS_DECLARE(coords_type)
            // TRAITS_DECLARE(coords_sys)
            TRAITS_DECLARE(type_name)
            TRAITS_DECLARE(repr)

            template <typename _Arr, size_t N, t_dimension... K>
                requires(sizeof...(K) > 1) && (dimension_t<_Arr[N]>::size() == sizeof...(K))
            struct access<_Arr[N], K...>;

            template <typename _Arr, size_t N, t_dimension K>
                requires(shape_idx::prod_v<dimension_t<_Arr[N]>> > K)
            struct access<_Arr[N], K>;
        } // namespace traits
#endif // MSVC_ONLY
    } // namespace details
} // namespace cpie

#undef TRAITS_DECLARE

#endif // CPIE_MLP_TENSOR_ARRAY_HXX