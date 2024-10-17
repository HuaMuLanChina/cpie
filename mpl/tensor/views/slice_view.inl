
#include "mpl/utls/shape_format.hpp"
#include "view_macros.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace views
        {
            /*
            TO DO   shape need review
            >>> b.shape
(           2, 3, 4)
            >>> b[1,2,:].shape
            (4,)
            >>> b[0:1,1:2,:].shape
            (1, 1, 4)
            >>> b[0:1,2,:].shape
            (1, 4)
            >>> b[0:1,1:2,:].shape
            */
            template <typename T, typename... _Tslices>
            class slice_view<T, type_list::typelist<_Tslices...>>
            {
                using slices = type_list::typelist<_Tslices...>;
                using _base_shape = dimension_t<T>;

            public:
                using value_type = value_type_t<T>;
                using shape = shape_slc::slice_shape_t<_base_shape, slices>;
                constexpr explicit slice_view(T &v) : _value{v}
                {
                }

                /// @brief Get a coordinate
                /// @tparam K coordinate to get
                /// @return the coordinate
                template <t_dimension K>
                constexpr decltype(auto) get() const
                {
                    // shape_idx::map_linear_2_select_t<shape, K> linear index K to select index shape(idx_sequence) within shape
                    // map_slice_i_2_base_i_t transform to original select index shape(idx_sequence) within _base_shape;
                    return cpie::mpl::get<shape_slc::map_slice_i_2_base_i_t<_base_shape, slices, shape_idx::map_linear_2_select_t<shape, K>>>(_value);
                }

                /// @brief Get a coordinate
                /// @tparam K coordinate to get
                /// @return the coordinate
                template <t_dimension... K>
                    requires(shape::size() == sizeof...(K)) && (shape::size() > 1)
                constexpr decltype(auto) get() const
                {
                    return cpie::mpl::get<shape_slc::map_slice_i_2_base_i_t<_base_shape, slices, shape_idx::shape<K...>>>(_value);
                }

                /// @brief Set a coordinate
                /// @tparam K coordinate to set
                template <t_dimension K>
                void set(const value_type &v)
                {
                    cpie::mpl::set<shape_slc::map_slice_i_2_base_i_t<_base_shape, slices, shape_idx::map_linear_2_select_t<shape, K>>>(_value, v);
                }

                /// @brief Set a coordinate
                /// @tparam K coordinate to set
                template <t_dimension... K>
                    requires(shape::size() == sizeof...(K)) && (shape::size() > 1)
                void set(const value_type &v)
                {
                    cpie::mpl::set<shape_slc::map_slice_i_2_base_i_t<_base_shape, slices, shape_idx::shape<K...>>>(_value, v);
                }

            private:
                T &_value;
            };

            template <typename T, typename... _Tslices>
            class const_slice_view<T, type_list::typelist<_Tslices...>>
            {
                using slices = type_list::typelist<_Tslices...>;
                using _base_shape = dimension_t<T>;

            public:
                using value_type = value_type_t<T>;
                using shape = shape_slc::slice_shape_t<_base_shape, slices>;
                constexpr explicit const_slice_view(const T &v) : _value{v}
                {
                }

                /// @brief Get a coordinate
                /// @tparam K coordinate to get
                /// @return the coordinate
                template <t_dimension K>
                constexpr decltype(auto) get() const
                {
                    // shape_idx::map_linear_2_select_t<shape, K> linear index K to select within shape
                    // map_slice_i_2_base_i_t transform to original select within _base_shape;
                    return cpie::mpl::get<shape_slc::map_slice_i_2_base_i_t<_base_shape, slices, shape_idx::map_linear_2_select_t<shape, K>>>(_value);
                }

                /// @brief Get a coordinate
                /// @tparam K coordinate to get
                /// @return the coordinate
                template <t_dimension... K>
                    requires(shape::size() == sizeof...(K)) && (shape::size() > 1)
                constexpr decltype(auto) get() const
                {
                    return cpie::mpl::get<shape_slc::map_slice_i_2_base_i_t<_base_shape, slices, shape_idx::shape<K...>>>(_value);
                }

            private:
                const T &_value;
            };

            template <typename _TslicesList, typename _TensorLike>
            constexpr auto make_slice::make_view(_TensorLike &t)
            {
                return slice_view<_TensorLike, _TslicesList>(t);
            };

            template <typename _TslicesList, typename _TensorLike>
            constexpr auto make_const_slice::make_view(const _TensorLike &v)
            {
                return const_slice_view<_TensorLike, _TslicesList>(v);
            };
        } // namespace views

        template <typename _TslicesList, typename _TensorLike>
            requires(!is_const_v<_TensorLike>)
        constexpr auto slice(_TensorLike &v)
        {
            return views::make_slice::template make_view<_TslicesList>(v);
        }

        template <typename _TslicesList, typename _TensorLike>
        constexpr auto cslice(const _TensorLike &v)
        {
            return views::make_const_slice::template make_view<_TslicesList>(v);
        }

        namespace traits
        {
            using namespace views;

            // template <typename T, typename Tslices>
            // struct is_const<slice_view<T, Tslices>> : std::false_type
            // {
            // };

            // template <typename T, typename Tslices>
            // struct is_const<const_slice_view<T, Tslices>> : std::true_type
            // {
            // };

            template <typename T, typename Tslices>
            struct is_contiguous<slice_view<T, Tslices>> : std::bool_constant<is_contiguous<T>::value && shape_slc::is_contiguous<Tslices>::value>
            {
            };

            template <typename T, typename Tslices>
            struct is_contiguous<const_slice_view<T, Tslices>> : std::bool_constant<is_contiguous<T>::value && shape_slc::is_contiguous<Tslices>::value>
            {
            };

            CPIE_VIEW_TRAITS_DEFINE_KS_T2(slice_view, _TensorLike, Tslices, slice)

            // template <typename T, typename Tslices>
            // struct is_view<slice_view<T, Tslices>> : std::true_type
            // {
            // };

            // template <typename T, typename Tslices>
            // struct is_view<const_slice_view<T, Tslices>> : std::true_type
            // {
            // };

            // template <typename T, typename Tslices>
            // struct dimension<slice_view<T, Tslices>>
            // {
            //     using type = slice_view<T, Tslices>::shape;
            // };

            // template <typename T, typename Tslices>
            // struct dimension<const_slice_view<T, Tslices>>
            // {
            //     using type = slice_view<T, Tslices>::shape;
            // };

            // template <typename T, typename Tslices, t_dimension... K>
            // struct access<slice_view<T, Tslices>, K...>
            // {
            //     static constexpr decltype(auto) get(const slice_view<T, Tslices> &p)
            //     {
            //         return p.template get<K...>();
            //     }

            //     static void set(slice_view<T, Tslices> &p, const value_type_t<T> &v)
            //     {
            //         p.template set<K...>(v);
            //     }
            // };

            // template <typename T, typename Tslices, t_dimension... K>
            // struct access<const_slice_view<T, Tslices>, K...>
            // {
            //     static constexpr decltype(auto) get(const const_slice_view<T, Tslices> &p)
            //     {
            //         return p.template get<K...>();
            //     }
            // };

            // template <typename T, typename Tslices>
            // struct value_type<slice_view<T, Tslices>>
            // {
            //     using type = value_type_t<T>;
            // };

            // template <typename T, typename Tslices>
            // struct value_type<const_slice_view<T, Tslices>>
            // {
            //     using type = value_type_t<T>;
            // };

            // template <typename T, typename Tslices>
            // struct type_name<slice_view<T, Tslices>>
            // {
            //     inline constexpr static const std::string name()
            //     {
            //         const std::string a = type_name<typename slice_view<T, Tslices>::shape>::name();
            //         const std::string b = a + type_name<value_type_t<T>>::name();
            //         const std::string c = "slice:" + b;
            //         // type_name<value_type>::name() 必须返回const 否则会“堆分配的内存”
            //         return c;
            //     }
            // };

            // template <typename T, typename Tslices>
            // struct type_name<const_slice_view<T, Tslices>>
            // {
            //     inline constexpr static const std::string name()
            //     {
            //         const std::string a = type_name<typename const_slice_view<T, Tslices>::shape>::name();
            //         const std::string b = a + type_name<value_type_t<T>>::name();
            //         const std::string c = "cslice:" + b;
            //         // type_name<value_type>::name() 必须返回const 否则会“堆分配的内存”
            //         return c;
            //     }
            // };

            // template <typename T, typename Tslices>
            // struct repr<slice_view<T, Tslices>>
            // {
            //     constexpr static std::string str(const slice_view<T, Tslices> &v)
            //     {
            //         return utls::shape_format(v);
            //     }
            // };

            // template <typename T, typename Tslices>
            // struct repr<const_slice_view<T, Tslices>>
            // {
            //     constexpr static std::string str(const const_slice_view<T, Tslices> &v)
            //     {
            //         return utls::shape_format(v);
            //     }
            // };
        } // namespace traits
    }
}