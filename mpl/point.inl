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
        \tparam Coords_Type 坐标数据类型
        \tparam Dimension 坐标数据维度
        \tparam Coords_Sys 坐标类型 example cs::cartesian
        */
        template <typename Coords_Type, typename Coords_Sys, t_dimension Dimension>
        class point
        {
        public:
            constexpr point() = default;

            constexpr explicit point(const Coords_Type (&arr)[Dimension])
            {
                std::copy(arr, arr + Dimension, _value);
            }

            template <t_dimension D = Dimension>
                requires details::equal<D, 1>::value
            constexpr explicit point(const Coords_Type &x)
                : _value{x}
            {
            }

            template <t_dimension D = Dimension>
                requires details::equal<D, 2>::value
            constexpr explicit point(const Coords_Type &x, const Coords_Type &y)
                : _value{x, y}
            {
            }

            template <t_dimension D = Dimension>
                requires details::equal<D, 3>::value
            constexpr explicit point(const Coords_Type &x, const Coords_Type &y, const Coords_Type &z)
                : _value{x, y, z}
            {
            }

            template <t_dimension D = Dimension>
                requires details::equal<D, 4>::value
            constexpr explicit point(const Coords_Type &x, const Coords_Type &y, const Coords_Type &z, const Coords_Type &w)
                : _value{x, y, z, w}
            {
            }

            /// @brief Get a coordinate
            /// @tparam K coordinate to get
            /// @return the coordinate
            template <t_dimension K>
                requires details::gt_than<Dimension, K>::value
            constexpr Coords_Type const &get() const
            {
                return _value[K];
            }

            /// @brief Set a coordinate
            /// @tparam K coordinate to set
            template <t_dimension K>
                requires details::gt_than<Dimension, K>::value
            void set(const Coords_Type &v)
            {
                _value[K] = v;
            }

            Coords_Type const &x() const
            {
                return _value[0];
            }

            void x(const Coords_Type &v)
            {
                _value[0] = v;
            }

            template <t_dimension D = Dimension>
                requires details::gteq_than<D, 2>::value
            Coords_Type const &y() const
            {
                return _value[1];
            }

            template <t_dimension D = Dimension>
                requires details::gteq_than<D, 2>::value
            void y(const Coords_Type &v)
            {
                _value[1] = v;
            }

            template <t_dimension D = Dimension>
                requires details::gteq_than<D, 3>::value
            Coords_Type const &z() const
            {
                return _value[2];
            }

            template <t_dimension D = Dimension>
                requires details::gteq_than<D, 3>::value
            void z(const Coords_Type &v)
            {
                _value[2] = v;
            }

            template <t_dimension D = Dimension>
                requires details::gteq_than<D, 4>::value
            Coords_Type const &w() const
            {
                return _value[3];
            }

            template <t_dimension D = Dimension>
                requires details::gteq_than<D, 4>::value
            void w(const Coords_Type &v)
            {
                _value[3] = v;
            }

        private:
            Coords_Type _value[Dimension];
        };

        namespace traits
        {
            template <typename Coords_Type, typename Coords_Sys, t_dimension Dimension>
            struct dimension<point<Coords_Type, Coords_Sys, Dimension>>
            {
                using type = shape_idx::shape<Dimension>;
                static constexpr t_dimension value = Dimension;
            };

            template <typename Coords_Type, typename Coords_Sys, t_dimension Dimension, t_dimension K>
            struct access<point<Coords_Type, Coords_Sys, Dimension>, K>
            {
                static constexpr auto get(const point<Coords_Type, Coords_Sys, Dimension> &p)
                {
                    return p.template get<K>();
                }
                static void set(point<Coords_Type, Coords_Sys, Dimension> &p, const Coords_Type &v)
                {
                    p.template set<K>(v);
                }
            };

            template <typename Coords_Type, typename Coords_Sys, t_dimension Dimension>
            struct tag<point<Coords_Type, Coords_Sys, Dimension>>
            {
                using type = point_tag;
            };

            template <typename Coords_Type, typename Coords_Sys, t_dimension Dimension>
            struct data_type<point<Coords_Type, Coords_Sys, Dimension>>
            {
                using type = point<Coords_Type, Coords_Sys, Dimension>;
            };

            template <typename Coords_Type, typename Coords_Sys, t_dimension Dimension>
            struct coords_type<point<Coords_Type, Coords_Sys, Dimension>>
            {
                using type = Coords_Type;
            };

            template <typename Coords_Type, typename Coords_Sys, t_dimension Dimension>
            struct coords_sys<point<Coords_Type, Coords_Sys, Dimension>>
            {
                using type = Coords_Sys;
            };

            template <typename Coords_Type, typename Coords_Sys, t_dimension Dimension>
            struct type_name<point<Coords_Type, Coords_Sys, Dimension>>
            {
                inline constexpr static const std::string name()
                {
                    // type_name<Coords_Type>::name() 必须返回const 否则会“堆分配的内存”
                    return ("point:" + utls::itos<Dimension>() + type_name<Coords_Type>::name());
                }
            };
        } /*end traits*/
    } /*end mpl*/
} /*end cpie*/