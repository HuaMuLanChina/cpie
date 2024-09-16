
#include <type_traits>
#include <iostream>
#include "concept.hpp"
#include "shape.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace details_array
        {
            template <t_dimension... K>
            struct _array_get_set
            {
            };

            template <t_dimension Head, t_dimension... Tails>
            struct _array_get_set<Head, Tails...>
            {
                template <typename T>
                inline static constexpr auto get(const T &p)
                {
                    return _array_get_set<Tails...>::get(p[Head]);
                }

                template <typename T, typename V>
                inline static constexpr void set(T &p, const V &v)
                {
                    _array_get_set<Tails...>::set(p[Head], v);
                }
            };

            template <t_dimension Last>
            struct _array_get_set<Last>
            {
                template <typename T>
                inline static constexpr auto get(const T &v)
                {
                    return v[Last];
                }

                template <typename T, typename V>
                inline static constexpr void set(T &p, const V &v)
                {
                    p[Last] = v;
                }
            };
        };

        namespace shape_idx
        {
            namespace details
            {
                template <typename T>
                struct shape_from_arrayT
                {
                    using type = idx_sequence<t_dimension>;
                };

                template <typename _Arr, size_t N>
                struct shape_from_arrayT<_Arr[N]>
                {
                    using type = push_front_t<typename shape_from_arrayT<_Arr>::type, N>;
                };
            } // namespace details
        } // namespace shape

        namespace traits
        {
            template <concepts::Arr _T>
            struct dimension<_T>
            {
                using type = shape_idx::shape_from_array<_T>;
            };

            template <concepts::Arr _T, t_dimension... K>
                requires(sizeof...(K) > 1) && (dimension_t<_T>::size() == sizeof...(K))
            struct access<_T, K...>
            {
                using value_type = typename coords_type<_T>::type;

                static constexpr auto get(const _T &p)
                {
                    return details_array::_array_get_set<K...>::get(p);
                }

                static void set(_T &p, const value_type &v)
                {
                    details_array::_array_get_set<K...>::set(p, v);
                }
            };

            template <concepts::Arr _T, t_dimension K>
                requires(shape_idx::prod_v<dimension_t<_T>> > K)
            struct access<_T, K>
            {
                using value_type = typename coords_type<_T>::type;
                using pointer = std::add_pointer_t<value_type>;
                using const_pointer = std::add_pointer_t<std::add_const_t<value_type>>;

                static constexpr auto get(const _T &arr)
                {
                    const_pointer cp = reinterpret_cast<const_pointer>(arr);
                    return cp[K];
                }

                static void set(_T &arr, const value_type &v)
                {
                    pointer p = reinterpret_cast<pointer>(arr);
                    p[K] = v;
                }
            };

            template <concepts::Arr _T>
            struct tag<_T>
            {
                using type = tensor_tag;
            };

            template <concepts::Arr _T>
            struct data_type<_T>
            {
                using type = _T;
            };

            template <concepts::Arr _T>
            struct coords_type<_T>
            {
                using type = std::remove_all_extents_t<_T>;
            };

            template <concepts::Arr _T>
            struct type_name<_T>
            {
                inline constexpr static const std::string name()
                {
                    // return "Array" + type_name<dimension_t<_T>>;
                    return "array" + type_name<dimension_t<_T>>::name();
                }
            };
        } // namespace traits

        // namespace views
        // {
        //     template <concepts::Arr _T>
        //     struct make_slice_view<_T>
        //     {
        //         template <typename _Tslices>
        //         constexpr static auto make_view(_T &v)
        //         {
        //             return slice_view<_T,_Tslices>(v);
        //         }
        //     };

        //     template <concepts::Arr _T>
        //     struct make_const_slice_view<_T>
        //     {
        //         template <typename _Tslices>
        //         constexpr static auto make_view(const _T &v)
        //         {
        //             return const_slice_view<_T,_Tslices>(v);
        //         }
        //     };

        //     template <concepts::Arr _T>
        //     struct make_reshape_view<_T>
        //     {};

        //     template <concepts::Arr _T>
        //     struct make_const_reshape_view<_T>
        //     {};
        // } /*end views*/
    } // namespace details
} // namespace cpie