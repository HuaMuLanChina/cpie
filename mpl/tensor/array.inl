
#include <type_traits>
#include <iostream>
#include "mpl/concept.hpp"
#include "mpl/shape.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace details
        {
            template <t_dimension... K>
            struct _array_get_set
            {
            };

            template <t_dimension Head, t_dimension... Tails>
            struct _array_get_set<Head, Tails...>
            {
                template <typename T>
                inline static constexpr decltype(auto) get(const T &p)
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
                inline static constexpr auto &get(const T &v)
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
            template <typename _Arr, size_t N>
            struct is_const<_Arr[N]> : std::false_type
            {
            };

            template <typename _Arr, size_t N>
            struct is_const<const _Arr[N]> : std::true_type
            {
            };

            template <typename _Arr, size_t N>
            struct is_contiguous<_Arr[N]> : std::true_type
            {
            };

            template <typename _Arr, size_t N>
            struct is_contiguous<const _Arr[N]> : std::true_type
            {
            };

            template <typename _Arr, size_t N>
            struct is_view<_Arr[N]> : std::false_type
            {
            };

            template <typename _Arr, size_t N>
            struct is_view<const _Arr[N]> : std::false_type
            {
            };

            template <typename _Arr, size_t N>
            struct is_const_view<_Arr[N]> : std::false_type
            {
            };

            template <typename _Arr, size_t N>
            struct is_const_view<const _Arr[N]> : std::false_type
            {
            };

            template <typename _Arr, size_t N>
            struct dimension<_Arr[N]>
            {
                using type = shape_idx::shape_from_array<_Arr[N]>;
            };

            template <typename _Arr, size_t N>
            struct dimension<const _Arr[N]>
            {
                using type = typename dimension<_Arr[N]>::type;
            };

            template <typename _Arr, size_t N, t_dimension... K>
                requires(sizeof...(K) > 1) && (dimension_t<_Arr[N]>::size() == sizeof...(K))
            struct access<_Arr[N], K...>
            {
                using _T = _Arr[N];
                using value_type = typename coords_type<_T>::type;

                static constexpr decltype(auto) get(const _T &p)
                {
                    return details::_array_get_set<K...>::get(p);
                }

                static void set(_T &p, const value_type &v)
                {
                    details::_array_get_set<K...>::set(p, v);
                }
            };

            template <typename _Arr, size_t N, t_dimension... K>
                requires(sizeof...(K) > 1) && (dimension_t<_Arr[N]>::size() == sizeof...(K))
            struct access<const _Arr[N], K...>
            {
                using _T = _Arr[N];
                using value_type = typename coords_type<_T>::type;

                static constexpr decltype(auto) get(const _T &p)
                {
                    return details::_array_get_set<K...>::get(p);
                }
            };

            template <typename _Arr, size_t N, t_dimension K>
                requires(shape_idx::prod_v<dimension_t<_Arr[N]>> > K)
            struct access<_Arr[N], K>
            {
                using _T = _Arr[N];
                using value_type = typename coords_type<_T>::type;
                using pointer = std::add_pointer_t<value_type>;
                using const_pointer = std::add_pointer_t<std::add_const_t<value_type>>;

                static constexpr auto &get(const _T &arr)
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

            template <typename _Arr, size_t N, t_dimension K>
                requires(shape_idx::prod_v<dimension_t<_Arr[N]>> > K)
            struct access<const _Arr[N], K>
            {
                using _T = _Arr[N];
                using value_type = typename coords_type<_T>::type;
                using pointer = std::add_pointer_t<value_type>;
                using const_pointer = std::add_pointer_t<std::add_const_t<value_type>>;

                static constexpr auto &get(const _T &arr)
                {
                    const_pointer cp = reinterpret_cast<const_pointer>(arr);
                    return cp[K];
                }
            };

            template <typename _Arr, size_t N>
            struct tag<_Arr[N]>
            {
                using type = tensor_tag;
            };

            template <typename _Arr, size_t N>
            struct tag<const _Arr[N]>
            {
                using type = typename tag<_Arr[N]>::type;
            };

            template <typename _Arr, size_t N>
            struct data_type<_Arr[N]>
            {
                using type = _Arr[N];
            };

            template <typename _Arr, size_t N>
            struct data_type<const _Arr[N]>
            {
                using type = typename data_type<_Arr[N]>::type;
            };

            template <typename _Arr, size_t N>
            struct coords_type<_Arr[N]>
            {
                using type = std::remove_all_extents_t<_Arr[N]>;
            };

            template <typename _Arr, size_t N>
            struct coords_type<const _Arr[N]>
            {
                using type = typename coords_type<_Arr[N]>::type;
            };

            template <typename _Arr, size_t N>
            struct type_name<_Arr[N]>
            {
                inline constexpr static const std::string name()
                {
                    // return "Array" + type_name<dimension_t<_T>>;
                    return "array" + type_name<typename coords_type<_Arr[N]>::type>::name() + type_name<dimension_t<_Arr[N]>>::name();
                }
            };

            template <typename _Arr, size_t N>
            struct type_name<const _Arr[N]>
            {
                inline constexpr static const std::string name()
                {
                    // return "Array" + type_name<dimension_t<_T>>;
                    return type_name<_Arr[N]>::name();
                }
            };

            template <typename _Arr, size_t N>
            struct repr<_Arr[N]>
            {
                using _T = _Arr[N];
                constexpr static std::string str(const _T &v)
                {
                    return utls::shape_format(v);
                }
            };

            template <typename _Arr, size_t N>
            struct repr<const _Arr[N]>
            {
                using _T = _Arr[N];
                constexpr static std::string str(const _T &v)
                {
                    return utls::shape_format(v);
                }
            };
        } // namespace traits
    } // namespace details
} // namespace cpie