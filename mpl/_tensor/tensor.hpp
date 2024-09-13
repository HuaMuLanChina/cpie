#ifndef PIE_GEOMETRY_MLP_TENSOR_TENSOR_HPP
#define PIE_GEOMETRY_MLP_TENSOR_TENSOR_HPP

#include <initializer_list>
#include <algorithm>
#include "virtual_primary_template.hpp"
#include "shape.hpp"
#include "slice_view.hpp"
#include "to_range.hpp"
#include "mpl/utls/for_range_i.hpp"
#include "mpl/utls/shape_format.hpp"

namespace cpie
{
    namespace mpl
    {
        enum class mem_order
        {
            col_major,
            row_major
        };

        /*!
        \brief tensor
        \details 多维表示.
        \ingroup geometry
        \tparam Coords_Type 数据类型
        \tparam Coords_Sys 坐标类型 example cs::cartesian
        \tparam Dim 数据维度
        \tparam mem_order row_major or col_major(opengl)
        */
        template <typename Coords_Type, typename Shape, typename Coords_Sys = cs::cartesian, mem_order Order = mem_order::col_major>
        class tensor;

        template <typename Coords_Type, typename Coords_Sys, mem_order Order, t_dimension... Dim>
        class tensor<Coords_Type, shape_idx::shape<Dim...>, Coords_Sys, Order>
        {
        public:
            // using type = tensor;
            using shape = shape_idx::shape<Dim...>;
            // using AXIS_TRANSPOE = shape_idx::reverse_t<AXIS>;

            constexpr tensor() = default;

            template <typename>
                requires(!shape_idx::is_shape_1_v<shape>)
            constexpr explicit tensor(const Coords_Type &v)
            {
                std::fill(_value, _value + (... * Dim), v);
            }

            constexpr explicit tensor(const tensor &v) = default;
            // {
            //     std::copy(v._value, v._value + (... * Dim), _value);
            // }

            constexpr explicit tensor(const Coords_Type (&arr)[(... * Dim)])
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
            constexpr Coords_Type const &get() const
            {
                return _value[K];
            }

            /// @brief Use indices K to select data
            /// @tparam K indices
            /// @return the data at K
            template <t_dimension... K>
                requires(shape::size() == sizeof...(K)) && (shape::size() > 1) && (sizeof...(K) > 1)
            constexpr Coords_Type const &get() const
            {
                return _value[shape_idx::map_indices_2_linear_v<shape, K...>];
            }

            /// @brief Set use a flattened linear address K
            /// @tparam K linear address
            template <t_dimension K>
            // requires dimension_requires::gt_than<Dim, k>::value
            void set(const Coords_Type &v)
            {
                _value[K] = v;
            }

            /// @brief Use indices K to set data
            /// @tparam K indices
            template <t_dimension... K>
                requires(shape::size() == sizeof...(K)) && (shape::size() > 1)
            void set(const Coords_Type &v)
            {
                _value[shape_idx::map_indices_2_linear_v<shape, K...>] = v;
            }

            constexpr views::trange<tensor> trange()
            {
                return views::trange<tensor>(_value);
            }

            template <typename slices>
                requires(slices::size() == shape::size())
            constexpr views::slice_view<tensor, slices> to_slice()
            {
                return views::slice_view<tensor, slices>{*this};
            }

            template <typename slices>
                requires(slices::size() == shape::size())
            constexpr views::const_slice_view<tensor, slices> to_slice() const
            {
                return views::const_slice_view<tensor, slices>{*this};
            }

        private:
            Coords_Type _value[(... * Dim)];
        };

        namespace traits
        {
            template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order>
            struct dimension<tensor<Coords_Type, Shape, Coords_Sys, order>>
            {
                using type = Shape;
            };

            template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order, typename NewShape>
            struct shape_replacement<tensor<Coords_Type, Shape, Coords_Sys, order>, NewShape>
            {
                using type = tensor<Coords_Type, NewShape, Coords_Sys, order>;
            };

            template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order, t_dimension... K>
            struct access<tensor<Coords_Type, Shape, Coords_Sys, order>, K...>
            {
                static constexpr decltype(auto) get(const tensor<Coords_Type, Shape, Coords_Sys, order> &p)
                {
                    return p.template get<K...>();
                }
                static void set(tensor<Coords_Type, Shape, Coords_Sys, order> &p, const Coords_Type &v)
                {
                    p.template set<K...>(v);
                }
            };

            // /// @brief support shape<1> tensor as numeric_scalar_value when doing math
            // template <typename Coords_Type, typename Coords_Sys, mem_order order, t_dimension... K>
            // struct access<tensor<Coords_Type, shape_idx::shape<1>, Coords_Sys, order>, K...>
            // {
            //     static constexpr auto get(const tensor<Coords_Type, shape_idx::shape<1>, Coords_Sys, order> &p)
            //     {
            //         return p.template get<0>();
            //     }

            //     static void set(tensor<Coords_Type, shape_idx::shape<1>, Coords_Sys, order> &p, const Coords_Type &v)
            //     {
            //         p.template set<K...>(v);
            //     }
            // };

            template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order>
            struct tag<tensor<Coords_Type, Shape, Coords_Sys, order>>
            {
                using type = tensor_tag;
            };

            template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order>
            struct data_type<tensor<Coords_Type, Shape, Coords_Sys, order>>
            {
                using type = tensor<Coords_Type, Shape, Coords_Sys, order>;
            };

            template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order>
            struct coords_type<tensor<Coords_Type, Shape, Coords_Sys, order>>
            {
                using type = Coords_Type;
            };

            template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order>
            struct coords_sys<tensor<Coords_Type, Shape, Coords_Sys, order>>
            {
                using type = Coords_Sys;
            };

            template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order>
            struct type_name<tensor<Coords_Type, Shape, Coords_Sys, order>>
            {
                inline constexpr static const std::string name()
                {
                    // type_name<Coords_Type>::name() 必须返回const 否则会“堆分配的内存”
                    return ("tensor:" + type_name<Shape>::name() + type_name<Coords_Type>::name());
                }
            };

            template <typename Coords_Type, typename Shape, typename Coords_Sys, mem_order order>
            struct repr<tensor<Coords_Type, Shape, Coords_Sys, order>>
            {
                constexpr static void print(const tensor<Coords_Type, Shape, Coords_Sys, order> &v, size_t max_len=1)
                {
                    std::cout << type_name<tensor<Coords_Type, Shape, Coords_Sys, order>>::name()<< std::endl;
                    std::cout << utls::shape_format(v,max_len) << std::endl;
                }
            };
        } // namespace traits
    } // namespace mpl
} // namespace cpie

#endif