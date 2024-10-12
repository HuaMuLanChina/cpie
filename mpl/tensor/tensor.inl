#include <initializer_list>
#include <algorithm>
#include "views/slice_view.hpp"
#include "mpl/utls/for_range_i.hpp"
#include "mpl/utls/shape_format.hpp"
#include "mpl/virtual_primary_template.hpp"

namespace cpie
{
    namespace mpl
    {
        // using foward declaration for class functions?
        template <typename Data_Type, mem_order Order, t_dimension... Dim>
        class tensor<Data_Type, shape_idx::shape<Dim...>, Order>
        {
        public:
            // using type = tensor;
            using shape = shape_idx::shape<Dim...>;
            // using AXIS_TRANSPOE = shape_idx::reverse_t<AXIS>;

            constexpr tensor() = default;

            template <typename>
                requires(!shape_idx::is_shape_1_v<shape>)
            constexpr explicit tensor(const Data_Type &v)
            {
                std::fill(_value, _value + (... * Dim), v);
            }

            constexpr explicit tensor(const tensor &v) = default;

            constexpr explicit tensor(const Data_Type (&arr)[(... * Dim)])
            {
                std::copy(arr, arr + (... * Dim), _value);
            }

            template <typename T, typename slices>
                requires(shape_idx::shape_equivalent_v<shape, dimension_t<views::slice_view<T, slices>>>)
            constexpr explicit tensor(const views::slice_view<T, slices> &v)
            {
                utls::for_range_i<(... * Dim)>(
                    [&](auto i)
                    {
                        _value[i] = v.template get<i>();
                    });
            }

            template <typename T, typename slices>
                requires(shape_idx::shape_equivalent_v<shape, dimension_t<views::const_slice_view<T, slices>>>)
            constexpr explicit tensor(const views::const_slice_view<T, slices> &v)
            {
                utls::for_range_i<(... * Dim)>(
                    [&](auto i)
                    {
                        _value[i] = v.template get<i>();
                    });
            }

            /// @brief Get use a flattened linear address K
            /// @tparam K  to get
            /// @return the data at K
            template <t_dimension K>
                requires((shape_idx::prod_v<shape>) > K)
            constexpr Data_Type const &get() const
            {
                return _value[K];
            }

            /// @brief Use indices K to select data
            /// @tparam K indices
            /// @return the data at K
            template <t_dimension... K>
                requires(shape::size() == sizeof...(K)) && (shape::size() > 1) && (sizeof...(K) > 1)
            constexpr Data_Type const &get() const
            {
                return _value[shape_idx::map_indices_2_linear_v<shape, K...>];
            }

            /// @brief Set use a flattened linear address K
            /// @tparam K linear address
            template <t_dimension K>
            // requires dimension_requires::gt_than<Dim, k>::value
            void set(const Data_Type &v)
            {
                _value[K] = v;
            }

            /// @brief Use indices K to set data
            /// @tparam K indices
            template <t_dimension... K>
                requires(shape::size() == sizeof...(K)) && (shape::size() > 1)
            void set(const Data_Type &v)
            {
                _value[shape_idx::map_indices_2_linear_v<shape, K...>] = v;
            }

        private:
            Data_Type _value[(... * Dim)];
        };

        template <typename Data_Type, mem_order Order, t_dimension... Dim>
        class Tensor<Data_Type, shape_idx::shape<Dim...>, Order>
        {
        public:
            using shape = shape_idx::shape<Dim...>;

            constexpr explicit Tensor(Data_Type *v) : _value{v}
            {
            }

            /// @brief Get use a flattened linear address K
            /// @tparam K  to get
            /// @return the data at K
            template <t_dimension K>
                requires((shape_idx::prod_v<shape>) > K)
            constexpr Data_Type const &get() const
            {
                return _value[K];
            }

            /// @brief Use indices K to select data
            /// @tparam K indices
            /// @return the data at K
            template <t_dimension... K>
                requires(shape::size() == sizeof...(K)) && (shape::size() > 1) && (sizeof...(K) > 1)
            constexpr Data_Type const &get() const
            {
                return _value[shape_idx::map_indices_2_linear_v<shape, K...>];
            }

            /// @brief Set use a flattened linear address K
            /// @tparam K linear address
            template <t_dimension K>
            // requires dimension_requires::gt_than<Dim, k>::value
            void set(const Data_Type &v)
            {
                _value[K] = v;
            }

            /// @brief Use indices K to set data
            /// @tparam K indices
            template <t_dimension... K>
                requires(shape::size() == sizeof...(K)) && (shape::size() > 1)
            void set(const Data_Type &v)
            {
                _value[shape_idx::map_indices_2_linear_v<shape, K...>] = v;
            }

        private:
            Data_Type *_value;
        };

        namespace traits
        {
            template <typename Data_Type, typename Shape, mem_order order>
            struct is_const<tensor<Data_Type, Shape, order>> : std::false_type
            {
            };

            template <typename Data_Type, typename Shape, mem_order order>
            struct is_contiguous<tensor<Data_Type, Shape, order>> : std::true_type
            {
            };

            template <typename Data_Type, typename Shape, mem_order order>
            struct is_view<tensor<Data_Type, Shape, order>> : std::false_type
            {
            };

            template <typename Data_Type, typename Shape, mem_order order>
            struct dimension<tensor<Data_Type, Shape, order>>
            {
                using type = Shape;
            };

            template <typename Data_Type, typename Shape, mem_order order, t_dimension... K>
            struct access<tensor<Data_Type, Shape, order>, K...>
            {
                static constexpr decltype(auto) get(const tensor<Data_Type, Shape, order> &p)
                {
                    return p.template get<K...>();
                }
                static void set(tensor<Data_Type, Shape, order> &p, const Data_Type &v)
                {
                    p.template set<K...>(v);
                }
            };

            template <typename Data_Type, typename Shape, mem_order order>
            struct tag<tensor<Data_Type, Shape, order>>
            {
                using type = tensor_tag;
            };

            template <typename Data_Type, typename Shape, mem_order order>
            struct my_type<tensor<Data_Type, Shape, order>>
            {
                using type = tensor<Data_Type, Shape, order>;
            };

            template <typename Data_Type, typename Shape, mem_order order>
            struct data_type<tensor<Data_Type, Shape, order>>
            {
                using type = Data_Type;
            };

            template <typename Data_Type, typename Shape, mem_order order>
            struct type_name<tensor<Data_Type, Shape, order>>
            {
                inline constexpr static const std::string name()
                {
                    // type_name<Data_Type>::name() 必须返回const 否则会“堆分配的内存”
                    return ("tensor:" + type_name<Shape>::name() + type_name<Data_Type>::name());
                }
            };

            template <typename Data_Type, typename Shape, mem_order order>
            struct repr<tensor<Data_Type, Shape, order>>
            {
                constexpr static std::string str(const tensor<Data_Type, Shape, order> &v)
                {
                    return utls::shape_format(v);
                }
            };

            template <typename Data_Type, typename Shape, mem_order order>
            struct is_const<Tensor<Data_Type, Shape, order>> : std::false_type
            {
            };

            template <typename Data_Type, typename Shape, mem_order order>
            struct is_contiguous<Tensor<Data_Type, Shape, order>> : std::true_type
            {
            };

            template <typename Data_Type, typename Shape, mem_order order>
            struct is_view<Tensor<Data_Type, Shape, order>> : std::false_type
            {
            };

            template <typename Data_Type, typename Shape, mem_order order>
            struct dimension<Tensor<Data_Type, Shape, order>>
            {
                using type = Shape;
            };

            template <typename Data_Type, typename Shape, mem_order order, t_dimension... K>
            struct access<Tensor<Data_Type, Shape, order>, K...>
            {
                static constexpr decltype(auto) get(const Tensor<Data_Type, Shape, order> &p)
                {
                    return p.template get<K...>();
                }
                static void set(Tensor<Data_Type, Shape, order> &p, const Data_Type &v)
                {
                    p.template set<K...>(v);
                }
            };

            template <typename Data_Type, typename Shape, mem_order order>
            struct tag<Tensor<Data_Type, Shape, order>>
            {
                using type = tensor_tag;
            };

            template <typename Data_Type, typename Shape, mem_order order>
            struct my_type<Tensor<Data_Type, Shape, order>>
            {
                using type = Tensor<Data_Type, Shape, order>;
            };

            template <typename Data_Type, typename Shape, mem_order order>
            struct data_type<Tensor<Data_Type, Shape, order>>
            {
                using type = Data_Type;
            };

            template <typename Data_Type, typename Shape, mem_order order>
            struct type_name<Tensor<Data_Type, Shape, order>>
            {
                inline constexpr static const std::string name()
                {
                    // type_name<Data_Type>::name() 必须返回const 否则会“堆分配的内存”
                    return ("Tensor:" + type_name<Shape>::name() + type_name<Data_Type>::name());
                }
            };

            template <typename Data_Type, typename Shape, mem_order order>
            struct repr<Tensor<Data_Type, Shape, order>>
            {
                constexpr static std::string str(const Tensor<Data_Type, Shape, order> &v)
                {
                    return utls::shape_format(v);
                }
            };
        } // namespace traits
    } // namespace mpl
} // namespace cpie