#ifndef PIE_GEOMETRY_MPL_ALGRITHM_DISTANCE_HPP
#define PIE_GEOMETRY_MPL_ALGRITHM_DISTANCE_HPP

/*
    Refer:
    https://www.boost.org/doc/libs/1_85_0/libs/geometry/doc/html/geometry/reference/models/model_point.html
*/

#include "mpl/virtual_primary_template.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace alg
        {
            namespace dispatch
            {
                template <typename Tag0, typename Tag1, typename P0, typename P1, typename S>
                struct distance;
            }

            namespace strategy
            {
                template <typename T>
                struct cartesian_distance;;

                template <typename CS0, typename CS1, typename P0, typename P1, t_dimension Dim>
                struct strategy_distance;

                template <typename P0, typename P1, t_dimension Dim>
                struct strategy_distance<cs::cartesian, cs::cartesian, P0, P1, Dim>;

                template <typename P0, typename P1>
                struct default_strategy_distance;

            } // namespace strategy

            template <typename P0, typename P1>
            auto distance(const P0 &p0, const P1 &p1);
        }
    } /*end mpl*/
} /*end cpie*/

#include "distance.inl"

#endif