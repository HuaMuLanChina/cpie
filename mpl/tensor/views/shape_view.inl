#include "view_macros.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace views
        {
            template <typename T, typename Tshape>
                requires(shape_idx::prod_v<dimension_t<T>> == shape_idx::prod_v<Tshape>)
            class shape_view
            {
            public:
                using value_type = value_type_t<T>;
                using shape = Tshape;
                constexpr explicit shape_view(T &v) : _value{v}
                {
                }

                /// @brief Get use a flattened linear address K
                /// @tparam K  to get
                /// @return the data at K
                template <t_dimension K>
                constexpr decltype(auto) get() const
                {
                    return cpie::mpl::get<K>(_value);
                }

                /// @brief Use indices K to select data
                /// @tparam K indices
                /// @return the data at K
                template <t_dimension... K>
                    requires(shape::size() == sizeof...(K)) && (shape::size() > 1)
                constexpr decltype(auto) get() const
                {
                    return cpie::mpl::get<shape_idx::map_indices_2_linear_v<shape, K...>>(_value);
                }

                /// @brief Set use a flattened linear address K
                /// @tparam K  to get
                template <t_dimension K>
                void set(const value_type &v)
                {
                    cpie::mpl::set<K>(_value, v);
                }

                /// @brief Use indices K to select data
                /// @tparam K indices
                template <t_dimension... K>
                    requires(shape::size() == sizeof...(K)) && (shape::size() > 1)
                void set(const value_type &v)
                {
                    cpie::mpl::set<shape_idx::map_indices_2_linear_v<shape, K...>>(_value, v);
                }

            private:
                T &_value;
            };

            template <typename T, typename Tshape>
                requires(shape_idx::prod_v<dimension_t<T>> == shape_idx::prod_v<Tshape>)
            class const_shape_view
            {
            public:
                using value_type = value_type_t<T>;
                using shape = Tshape;
                constexpr explicit const_shape_view(const T &v) : _value{v}
                {
                }

                /// @brief Get use a flattened linear address K
                /// @tparam K  to get
                /// @return the data at K
                template <t_dimension K>
                constexpr decltype(auto) get() const
                {
                    return cpie::mpl::get<K>(_value);
                }

                /// @brief Use indices K to select data
                /// @tparam K indices
                /// @return the data at K
                template <t_dimension... K>
                    requires(shape::size() == sizeof...(K)) && (shape::size() > 1)
                constexpr decltype(auto) get() const
                {
                    return cpie::mpl::get<shape_idx::map_indices_2_linear_v<shape, K...>>(_value);
                }

            private:
                const T &_value;
            };

            template <typename _TShape, typename _TensorLike>
            constexpr auto make_reshape::make_view(_TensorLike &v)
            {
                return shape_view<_TensorLike, _TShape>(v);
            };

            template <typename _TShape, typename _TensorLike>
            constexpr auto make_const_reshape::make_view(const _TensorLike &v)
            {
                return const_shape_view<_TensorLike, _TShape>(v);
            };
        } // namespace views

        template <typename _TShape, typename _TensorLike>
            requires(!is_const_v<_TensorLike>)
        constexpr auto reshape(_TensorLike &v)
        {
            return views::make_reshape::template make_view<_TShape>(v);
        }

        template <typename _TShape, typename _TensorLike>
        constexpr auto creshape(const _TensorLike &v)
        {
            return views::make_const_reshape::template make_view<_TShape>(v);
        }

        namespace traits
        {
            using namespace views;

            // template <typename T, typename Tshape>
            // struct is_const<shape_view<T, Tshape>> : std::false_type
            // {
            // };

            // template <typename T, typename Tshape>
            // struct is_const<const_shape_view<T, Tshape>> : std::true_type
            // {
            // };
            
            template <typename _TensorLike, typename Tshape>
            struct is_contiguous<shape_view<_TensorLike, Tshape>> : is_contiguous<_TensorLike>
            {
            };

            template <typename _TensorLike, typename Tshape>
            struct is_contiguous<const_shape_view<_TensorLike, Tshape>> : is_contiguous<_TensorLike>
            {
            };

            CPIE_VIEW_TRAITS_DEFINE_KS_T2(shape_view, _TensorLike, Tshape, reshape)

            // template <typename T, typename Tshape>
            // struct is_view<shape_view<T, Tshape>> : std::true_type
            // {
            // };

            // template <typename T, typename Tshape>
            // struct is_view<const_shape_view<T, Tshape>> : std::true_type
            // {
            // };

            // template <typename T, typename Tshape>
            // struct dimension<shape_view<T, Tshape>>
            // {
            //     using type = Tshape;
            // };

            // template <typename T, typename Tshape>
            // struct dimension<const_shape_view<T, Tshape>>
            // {
            //     using type = Tshape;
            // };

            // template <typename T, typename Tshape, t_dimension... K>
            // struct access<shape_view<T, Tshape>, K...>
            // {
            //     static constexpr decltype(auto) get(const shape_view<T, Tshape> &p)
            //     {
            //         return p.template get<K...>();
            //     }

            //     static void set(shape_view<T, Tshape> &p, const value_type_t<T> &v)
            //     {
            //         p.template set<K...>(v);
            //     }
            // };

            // template <typename T, typename Tshape, t_dimension... K>
            // struct access<const_shape_view<T, Tshape>, K...>
            // {
            //     static constexpr decltype(auto) get(const const_shape_view<T, Tshape> &p)
            //     {
            //         return p.template get<K...>();
            //     }
            // };

            // template <typename T, typename Tshape>
            // struct value_type<shape_view<T, Tshape>>
            // {
            //     using type = value_type_t<T>;
            // };

            // template <typename T, typename Tshape>
            // struct value_type<const_shape_view<T, Tshape>>
            // {
            //     using type = value_type_t<T>;
            // };

            // template <typename T, typename Tshape>
            // struct type_name<shape_view<T, Tshape>>
            // {
            //     inline constexpr static const std::string name()
            //     {
            //         const std::string a = type_name<Tshape>::name();
            //         const std::string b = a + type_name<value_type_t<T>>::name();
            //         const std::string c = "reshape:" + b;
            //         // type_name<value_type>::name() 必须返回const 否则会“堆分配的内存”
            //         return c;
            //     }
            // };

            // template <typename T, typename Tshape>
            // struct type_name<const_shape_view<T, Tshape>>
            // {
            //     inline constexpr static const std::string name()
            //     {
            //         const std::string a = type_name<Tshape>::name();
            //         const std::string b = a + type_name<value_type_t<T>>::name();
            //         const std::string c = "creshape:" + b;
            //         // type_name<value_type>::name() 必须返回const 否则会“堆分配的内存”
            //         return c;
            //     }
            // };

            // template <typename T, typename Tshape>
            // struct repr<shape_view<T, Tshape>>
            // {
            //     constexpr static std::string str(const shape_view<T, Tshape> &v)
            //     {
            //         return utls::shape_format(v);
            //     }
            // };

            // template <typename T, typename Tshape>
            // struct repr<const_shape_view<T, Tshape>>
            // {
            //     constexpr static std::string str(const const_shape_view<T, Tshape> &v)
            //     {
            //         return utls::shape_format(v);
            //     }
            // };
        } // namespace traits
    }
}
