#ifndef CPIE_MLP_TENSOR_ARRAY_HXX
#define CPIE_MLP_TENSOR_ARRAY_HXX

#include <type_traits>
#include <iostream>

#define TRAITS_DECLARE0(X)              \
    template <typename _Arr, size_t N> \
    struct X<_Arr[N]>;

#define TRAITS_DECLARE1(X)                                                                \
    template <typename _Arr, size_t N> \
    struct X<const _Arr[N]>;

#define TRAITS_DECLARE(X) \
    TRAITS_DECLARE0(X)    \
    TRAITS_DECLARE1(X)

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
            TRAITS_DECLARE(is_const)
            TRAITS_DECLARE(is_contiguous)
            TRAITS_DECLARE(is_view)
            TRAITS_DECLARE(is_const_view)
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

            template <typename _Arr, size_t N, t_dimension... K>
                requires(sizeof...(K) > 1) && (dimension_t<_Arr[N]>::size() == sizeof...(K))
            struct access<const _Arr[N], K...>;

            template <typename _Arr, size_t N, t_dimension K>
                requires(shape_idx::prod_v<dimension_t<_Arr[N]>> > K)
            struct access<const _Arr[N], K>;
        } // namespace traits
    } // namespace details
} // namespace cpie

#undef TRAITS_DECLARE0
#undef TRAITS_DECLARE1
#undef TRAITS_DECLARE

#endif // CPIE_MLP_TENSOR_ARRAY_HXX