#ifndef CPIE_MPL_POINT_HPP
#define CPIE_MPL_POINT_HPP

#include <initializer_list>
#include <algorithm>
#include "virtual_primary_template.hpp"
#include "shape.hpp"
#include "utls/to_string.hpp"

/*
    Refer:
    https://www.boost.org/doc/libs/1_85_0/libs/geometry/doc/html/geometry/reference/models/model_point.html
*/

namespace cpie
{
    namespace mpl
    {
        /*!
        \brief 点
        \details 几何表示点.
        \ingroup geometry
        \tparam Coords_Type 坐标数据类型
        \tparam Dimension 坐标数据维度
        \tparam Coords_Sys 坐标类型 example cs::cartesian
        */
        template <typename Coords_Type, typename Coords_Sys, t_dimension Dimension>
        class point;

        namespace traits
        {
            template <typename Coords_Type, typename Coords_Sys, t_dimension Dimension>
            struct dimension<point<Coords_Type, Coords_Sys, Dimension>>;

            template <typename Coords_Type, typename Coords_Sys, t_dimension Dimension, t_dimension K>
            struct access<point<Coords_Type, Coords_Sys, Dimension>, K>;

            template <typename Coords_Type, typename Coords_Sys, t_dimension Dimension>
            struct tag<point<Coords_Type, Coords_Sys, Dimension>>;

            template <typename Coords_Type, typename Coords_Sys, t_dimension Dimension>
            struct data_type<point<Coords_Type, Coords_Sys, Dimension>>;

            template <typename Coords_Type, typename Coords_Sys, t_dimension Dimension>
            struct coords_type<point<Coords_Type, Coords_Sys, Dimension>>;

            template <typename Coords_Type, typename Coords_Sys, t_dimension Dimension>
            struct coords_sys<point<Coords_Type, Coords_Sys, Dimension>>;

            template <typename Coords_Type, typename Coords_Sys, t_dimension Dimension>
            struct type_name<point<Coords_Type, Coords_Sys, Dimension>>;
        } /*end traits*/
    } /*end mpl*/
} /*end cpie*/

#include "point.inl"

#endif