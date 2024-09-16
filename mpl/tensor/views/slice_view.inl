
#include "shape.hpp"
#include "slice.hpp"
#include "virtual_primary_template.hpp"

using namespace std::string_literals;

namespace cpie
{
    namespace mpl
    {
        namespace views
        {
            template <typename T, typename... _Tslices>
            class slice_view<T, type_list::typelist<_Tslices...>>
            {
                using slices = type_list::typelist<_Tslices...>;
                using _base_shape = dimension_t<T>;

            public:
                using Coords_Type = coords_type_t<T>;
                using shape = shape_slc::slice_shape_t<_base_shape, slices>;
                constexpr explicit slice_view(T &v) : _value{v}
                {
                }

                /// @brief Get a coordinate
                /// @tparam K coordinate to get
                /// @return the coordinate
                template <t_dimension K>
                constexpr Coords_Type const &get() const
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
                constexpr Coords_Type const &get() const
                {
                    return cpie::mpl::get<shape_slc::map_slice_i_2_base_i_t<_base_shape, slices, shape_idx::shape<K...>>>(_value);
                }

                /// @brief Set a coordinate
                /// @tparam K coordinate to set
                template <t_dimension K>
                void set(const Coords_Type &v)
                {
                    cpie::mpl::set<shape_slc::map_slice_i_2_base_i_t<_base_shape, slices, shape_idx::map_linear_2_select_t<shape, K>>>(_value, v);
                }

                /// @brief Set a coordinate
                /// @tparam K coordinate to set
                template <t_dimension... K>
                    requires(_base_shape::size() == sizeof...(K)) && (shape::size() > 1)
                void set(const Coords_Type &v)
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
                using Coords_Type = coords_type_t<T>;
                using shape = shape_slc::slice_shape_t<_base_shape, slices>;
                constexpr explicit const_slice_view(const T &v) : _value{v}
                {
                }

                /// @brief Get a coordinate
                /// @tparam K coordinate to get
                /// @return the coordinate
                template <t_dimension K>
                constexpr Coords_Type const &get() const
                {
                    // shape_idx::map_linear_2_select_t<shape, K> linear index K to select within shape
                    // map_slice_i_2_base_i_t transform to original select within _base_shape;
                    return _value.get<shape_slc::map_slice_i_2_base_i_t<_base_shape, slices, shape_idx::map_linear_2_select_t<shape, K>>>();
                }

                /// @brief Get a coordinate
                /// @tparam K coordinate to get
                /// @return the coordinate
                template <t_dimension... K>
                    requires(shape::size() == sizeof...(K)) && (shape::size() > 1)
                constexpr Coords_Type const &get() const
                {
                    return _value.get<shape_slc::map_slice_i_2_base_i_t<_base_shape, slices, shape_idx::shape<K...>>>();
                }

            private:
                const T &_value;
            };

            // template <typename T, typename slices>
            // struct make_slice_view<slice_view<T, slices>>
            // {
            // };

            // template <typename T, typename slices>
            // struct make_slice_view<const_slice_view<T, slices>>
            // {};

            // template <typename T, typename slices>
            // struct make_const_slice_view<const_slice_view<T, slices>>
            // {};

            // template <typename T, typename slices>
            // struct make_reshape_view<slice_view<T, slices>>
            // {};

            // template <typename T, typename slices>
            // struct make_reshape_view<const_slice_view<T, slices>>
            // {};

            // template <typename T, typename slices>
            // struct make_const_reshape_view<const_slice_view<T, slices>>
            // {};
        } // namespace views

        namespace traits
        {
            using namespace views;

            template <typename T, typename slices>
            struct dimension<slice_view<T, slices>>
            {
                using type = slice_view<T, slices>::shape;
            };

            template <typename T, typename slices>
            struct dimension<const_slice_view<T, slices>>
            {
                using type = slice_view<T, slices>::shape;
            };

            // template <typename T, typename slices, typename NewShape>
            // struct reshape<slice_view<T, slices>, NewShape>
            // {
            //     using type = slice_view<typename reshape<T,NewShape>::type, slices>;
            // };

            template <typename T, typename slices, t_dimension... K>
            struct access<slice_view<T, slices>, K...>
            {
                static constexpr decltype(auto) get(const slice_view<T, slices> &p)
                {
                    return p.template get<K...>();
                }

                static void set(slice_view<T, slices> &p, const coords_type_t<T> &v)
                {
                    p.template set<K...>(v);
                }
            };

            template <typename T, typename slices, t_dimension... K>
            struct access<const_slice_view<T, slices>, K...>
            {
                static constexpr auto get(const const_slice_view<T, slices> &p)
                {
                    return p.template get<K...>();
                }
            };

            template <typename T, typename slices>
            struct tag<slice_view<T, slices>>
            {
                using type = tensor_tag;
            };

            template <typename T, typename slices>
            struct tag<const_slice_view<T, slices>>
            {
                using type = tensor_tag;
            };

            template <typename T, typename slices>
            struct data_type<slice_view<T, slices>>
            {
                using type = slice_view<T, slices>;
            };

            template <typename T, typename slices>
            struct data_type<const_slice_view<T, slices>>
            {
                using type = const_slice_view<T, slices>;
            };

            template <typename T, typename slices>
            struct coords_type<slice_view<T, slices>>
            {
                using type = coords_type_t<T>;
            };

            template <typename T, typename slices>
            struct coords_type<const_slice_view<T, slices>>
            {
                using type = coords_type_t<T>;
            };

            template <typename T, typename slices>
            struct coords_sys<slice_view<T, slices>>
            {
                using type = coords_sys_t<T>;
            };

            template <typename T, typename slices>
            struct coords_sys<const_slice_view<T, slices>>
            {
                using type = coords_sys_t<T>;
            };

            template <typename T, typename slices>
            struct type_name<slice_view<T, slices>>
            {
                inline constexpr static const std::string name()
                {
                    const std::string a = type_name<dimension_t<T>>::name();
                    const std::string b = a + type_name<coords_type_t<T>>::name();
                    const std::string c = "view:" + b;
                    // type_name<Coords_Type>::name() 必须返回const 否则会“堆分配的内存”
                    return c;
                }
            };

            template <typename T, typename slices>
            struct type_name<const_slice_view<T, slices>>
            {
                inline constexpr static const std::string name()
                {
                    const std::string a = type_name<dimension_t<T>>::name();
                    const std::string b = a + type_name<coords_type_t<T>>::name();
                    const std::string c = "view:" + b;
                    // type_name<Coords_Type>::name() 必须返回const 否则会“堆分配的内存”
                    return c;
                }
            };
        } // namespace traits
    }
}