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
                using Coords_Type = coords_type_t<T>;
                using shape = Tshape;
                constexpr explicit shape_view(T &v) : _value{v}
                {
                }

                /// @brief Get use a flattened linear address K
                /// @tparam K  to get
                /// @return the data at K
                template <t_dimension K>
                constexpr Coords_Type const &get() const
                {
                    return cpie::mpl::get<K>(_value);
                }

                /// @brief Use indices K to select data
                /// @tparam K indices
                /// @return the data at K
                template <t_dimension... K>
                    requires(shape::size() == sizeof...(K)) && (shape::size() > 1)
                constexpr Coords_Type const &get() const
                {
                    return cpie::mpl::get<shape_idx::map_indices_2_linear_v<shape, K...>>(_value);
                }

                /// @brief Set use a flattened linear address K
                /// @tparam K  to get
                template <t_dimension K>
                void set(const Coords_Type &v)
                {
                    cpie::mpl::set<K>(_value, v);
                }

                /// @brief Use indices K to select data
                /// @tparam K indices
                template <t_dimension... K>
                    requires(shape::size() == sizeof...(K)) && (shape::size() > 1)
                void set(const Coords_Type &v)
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
                using Coords_Type = coords_type_t<T>;
                using shape = Tshape;
                constexpr explicit const_shape_view(const T &v) : _value{v}
                {
                }

                /// @brief Get use a flattened linear address K
                /// @tparam K  to get
                /// @return the data at K
                template <t_dimension K>
                constexpr Coords_Type const &get() const
                {
                    return cpie::mpl::get<K>(_value);
                }

                /// @brief Use indices K to select data
                /// @tparam K indices
                /// @return the data at K
                template <t_dimension... K>
                    requires(shape::size() == sizeof...(K)) && (shape::size() > 1)
                constexpr Coords_Type const &get() const
                {
                    return cpie::mpl::get<shape_idx::map_indices_2_linear_v<shape, K...>>(_value);
                }

            private:
                const T &_value;
            };
        } // namespace views

        namespace traits
        {
            using namespace views;

            template <typename T, typename Tshape>
            struct is_const<shape_view<T, Tshape>> : std::false_type
            {
            };

            template <typename T, typename Tshape>
            struct is_const<const_shape_view<T, Tshape>> : std::true_type
            {
            };

            template <typename T, typename Tshape>
            struct is_contiguous<shape_view<T, Tshape>> : is_contiguous<T>
            {
            };

            template <typename T, typename Tshape>
            struct is_contiguous<const_shape_view<T, Tshape>> : is_contiguous<T>
            {
            };

            template <typename T, typename Tshape>
            struct is_view<shape_view<T, Tshape>> : std::true_type
            {
            };

            template <typename T, typename Tshape>
            struct is_view<const_shape_view<T, Tshape>> : std::true_type
            {
            };

            template <typename T, typename Tshape>
            struct is_const_view<shape_view<T, Tshape>> : std::false_type
            {
            };

            template <typename T, typename Tshape>
            struct is_const_view<const_shape_view<T, Tshape>> : std::true_type
            {
            };

            template <typename T, typename Tshape>
            struct dimension<shape_view<T, Tshape>>
            {
                using type = Tshape;
            };

            template <typename T, typename Tshape>
            struct dimension<const_shape_view<T, Tshape>>
            {
                using type = Tshape;
            };

            template <typename T, typename Tshape, t_dimension... K>
            struct access<shape_view<T, Tshape>, K...>
            {
                static constexpr decltype(auto) get(const shape_view<T, Tshape> &p)
                {
                    return p.template get<K...>();
                }

                static void set(shape_view<T, Tshape> &p, const coords_type_t<T> &v)
                {
                    p.template set<K...>(v);
                }
            };

            template <typename T, typename Tshape, t_dimension... K>
            struct access<const_shape_view<T, Tshape>, K...>
            {
                static constexpr decltype(auto) get(const const_shape_view<T, Tshape> &p)
                {
                    return p.template get<K...>();
                }
            };

            template <typename T, typename Tshape>
            struct tag<shape_view<T, Tshape>>
            {
                using type = tensor_tag;
            };

            template <typename T, typename Tshape>
            struct tag<const_shape_view<T, Tshape>>
            {
                using type = tensor_tag;
            };

            template <typename T, typename Tshape>
            struct data_type<shape_view<T, Tshape>>
            {
                using type = shape_view<T, Tshape>;
            };

            template <typename T, typename Tshape>
            struct data_type<const_shape_view<T, Tshape>>
            {
                using type = const_shape_view<T, Tshape>;
            };

            template <typename T, typename Tshape>
            struct coords_type<shape_view<T, Tshape>>
            {
                using type = coords_type_t<T>;
            };

            template <typename T, typename Tshape>
            struct coords_type<const_shape_view<T, Tshape>>
            {
                using type = coords_type_t<T>;
            };

            template <typename T, typename Tshape>
            struct coords_sys<shape_view<T, Tshape>>
            {
                using type = coords_sys_t<T>;
            };

            template <typename T, typename Tshape>
            struct coords_sys<const_shape_view<T, Tshape>>
            {
                using type = coords_sys_t<T>;
            };

            template <typename T, typename Tshape>
            struct type_name<shape_view<T, Tshape>>
            {
                inline constexpr static const std::string name()
                {
                    const std::string a = type_name<Tshape>::name();
                    const std::string b = a + type_name<coords_type_t<T>>::name();
                    const std::string c = "reshape:" + b;
                    // type_name<Coords_Type>::name() 必须返回const 否则会“堆分配的内存”
                    return c;
                }
            };

            template <typename T, typename Tshape>
            struct type_name<const_shape_view<T, Tshape>>
            {
                inline constexpr static const std::string name()
                {
                    const std::string a = type_name<Tshape>::name();
                    const std::string b = a + type_name<coords_type_t<T>>::name();
                    const std::string c = "creshape:" + b;
                    // type_name<Coords_Type>::name() 必须返回const 否则会“堆分配的内存”
                    return c;
                }
            };

            template <typename T, typename Tshape>
            struct repr<shape_view<T, Tshape>>
            {
                constexpr static std::string str(const shape_view<T, Tshape> &v)
                {
                    return utls::shape_format(v);
                }
            };

            template <typename T, typename Tshape>
            struct repr<const_shape_view<T, Tshape>>
            {
                constexpr static std::string str(const const_shape_view<T, Tshape> &v)
                {
                    return utls::shape_format(v);
                }
            };
        } // namespace traits
    }
}
