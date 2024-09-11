#ifndef PIE_GEOMETRY_MPL_POINT2_HPP
#define PIE_GEOMETRY_MPL_POINT2_HPP

#include "virtual_primary_template.hpp"

namespace cpie
{
    namespace mpl
    {
        /*
            for testing
        */
        struct point2
        {
            float x, y;
        };

        namespace traits
        {
            template <>
            struct access<point2, 0>
            {
                static auto get(const point2 &p) { return p.x; }
            };

            template <>
            struct access<point2, 1>
            {
                static auto get(const point2 &p) { return p.y; }
            };

            template <>
            struct dimension<point2> : std::integral_constant<t_dimension, 2>
            {
            };

            template <>
            struct tag<point2>
            {
                using type = point_tag;
            };

            template <>
            struct data_type<point2>
            {
                using type = point2;
            };

            template <>
            struct coords_sys<point2>
            {
                using type = cs::cartesian;
            };

            template <>
            struct coords_type<point2>
            {
                using type = float;
            };
        }/*end traits*/
    }/*end mpl*/
}/*end cpie*/
#endif