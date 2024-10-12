#include <initializer_list>
#include <algorithm>
#include "virtual_primary_template.hpp"
#include "shape.hpp"
#include "utls/to_string.hpp"

namespace cpie
{
    namespace mpl
    {
        /// @brief used to validating shape indices
        namespace details
        {
            /// @brief Vector Dimension constraint (Dim > N) && (Dim>0)
            /// @tparam Dim Dimension
            /// @tparam N compare to
            template <t_dimension Dim, t_dimension N>
            struct gt_than
            {
                static const bool value = (Dim > N);
            };

            /// @brief Vector Dimension constraint (Dim >= N) && (Dim>0)
            /// @tparam Dim Dimension
            /// @tparam N compare to
            template <t_dimension Dim, t_dimension N>
            struct gteq_than
            {
                static const bool value = (Dim >= N);
            };

            /// @brief Vector Dimension constraint (Dim == N) && (Dim>0)
            /// @tparam Dim Dimension
            /// @tparam N compare to
            template <t_dimension Dim, t_dimension N>
            struct equal
            {
                static const bool value = (Dim == N);
            };

        } /// details

        /*!
        \brief 点
        \details 几何表示点.
        \ingroup geometry
        \tparam Data_Type 坐标数据类型
        \tparam Dimension 坐标数据维度
        */
        template <typename Data_Type, t_dimension Dimension>
        class point
        {
        public:
            constexpr point() = default;

            constexpr explicit point(const Data_Type (&arr)[Dimension])
            {
                std::copy(arr, arr + Dimension, _value);
            }

            template <t_dimension D = Dimension>
                requires details::equal<D, 1>::value
            constexpr explicit point(const Data_Type &x)
                : _value{x}
            {
            }

            template <t_dimension D = Dimension>
                requires details::equal<D, 2>::value
            constexpr explicit point(const Data_Type &x, const Data_Type &y)
                : _value{x, y}
            {
            }

            template <t_dimension D = Dimension>
                requires details::equal<D, 3>::value
            constexpr explicit point(const Data_Type &x, const Data_Type &y, const Data_Type &z)
                : _value{x, y, z}
            {
            }

            template <t_dimension D = Dimension>
                requires details::equal<D, 4>::value
            constexpr explicit point(const Data_Type &x, const Data_Type &y, const Data_Type &z, const Data_Type &w)
                : _value{x, y, z, w}
            {
            }

            /// @brief Get a coordinate
            /// @tparam K coordinate to get
            /// @return the coordinate
            template <t_dimension K>
                requires details::gt_than<Dimension, K>::value
            constexpr Data_Type const &get() const
            {
                return _value[K];
            }

            /// @brief Set a coordinate
            /// @tparam K coordinate to set
            template <t_dimension K>
                requires details::gt_than<Dimension, K>::value
            void set(const Data_Type &v)
            {
                _value[K] = v;
            }

            Data_Type const &x() const
            {
                return _value[0];
            }

            void x(const Data_Type &v)
            {
                _value[0] = v;
            }

            template <t_dimension D = Dimension>
                requires details::gteq_than<D, 2>::value
            Data_Type const &y() const
            {
                return _value[1];
            }

            template <t_dimension D = Dimension>
                requires details::gteq_than<D, 2>::value
            void y(const Data_Type &v)
            {
                _value[1] = v;
            }

            template <t_dimension D = Dimension>
                requires details::gteq_than<D, 3>::value
            Data_Type const &z() const
            {
                return _value[2];
            }

            template <t_dimension D = Dimension>
                requires details::gteq_than<D, 3>::value
            void z(const Data_Type &v)
            {
                _value[2] = v;
            }

            template <t_dimension D = Dimension>
                requires details::gteq_than<D, 4>::value
            Data_Type const &w() const
            {
                return _value[3];
            }

            template <t_dimension D = Dimension>
                requires details::gteq_than<D, 4>::value
            void w(const Data_Type &v)
            {
                _value[3] = v;
            }

        private:
            Data_Type _value[Dimension];
        };

        namespace traits
        {
            template <typename Data_Type, t_dimension Dimension>
            struct is_const<point<Data_Type, Dimension>> : std::false_type
            {
            };

            template <typename Data_Type, t_dimension Dimension>
            struct is_contiguous<point<Data_Type, Dimension>> : std::true_type
            {
            };

            template <typename Data_Type, t_dimension Dimension>
            struct is_view<point<Data_Type, Dimension>> : std::false_type
            {
            };

            template <typename Data_Type, t_dimension Dimension>
            struct dimension<point<Data_Type, Dimension>>
            {
                using type = shape_idx::shape<Dimension>;
                static constexpr t_dimension value = Dimension;
            };

            template <typename Data_Type, t_dimension Dimension, t_dimension K>
            struct access<point<Data_Type, Dimension>, K>
            {
                static constexpr auto get(const point<Data_Type, Dimension> &p)
                {
                    return p.template get<K>();
                }
                static void set(point<Data_Type, Dimension> &p, const Data_Type &v)
                {
                    p.template set<K>(v);
                }
            };

            template <typename Data_Type, t_dimension Dimension>
            struct value_type<point<Data_Type, Dimension>>
            {
                using type = Data_Type;
            };

            template <typename Data_Type, t_dimension Dimension>
            struct type_name<point<Data_Type, Dimension>>
            {
                inline constexpr static const std::string name()
                {
                    // type_name<Data_Type>::name() 必须返回const 否则会“堆分配的内存”
                    return ("point:" + utls::itos<Dimension>() + type_name<Data_Type>::name());
                }
            };
        } /*end traits*/
    } /*end mpl*/
} /*end cpie*/