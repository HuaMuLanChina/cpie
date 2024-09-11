#ifndef PIE_GEOMETRY_MPL_ALGRITHM_DISTANCE_HPP
#define PIE_GEOMETRY_MPL_ALGRITHM_DISTANCE_HPP

/*
    Refer:
    https://www.boost.org/doc/libs/1_85_0/libs/geometry/doc/html/geometry/reference/models/model_point.html
*/

#include "mpl/virtual_primary_template.hpp"
#include "mpl/shape.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace alg
        {
            namespace detail
            {
                template <typename P0, typename P1, t_dimension Dim>
                struct L2Distance
                {
                    static auto apply(const P0 &p0, const P1 &p1)
                    {
                        auto dD = cpie::mpl::get<Dim - 1>(p0) - cpie::mpl::get<Dim - 1>(p1);
                        return dD * dD + L2Distance<P0, P1, Dim - 1>::apply(p0, p1);
                    }
                };

                template <typename P0, typename P1>
                struct L2Distance<P0, P1, 0>
                {
                    static auto apply(const P0 &p0, const P1 &p1)
                    {
                        return 0;
                    }
                };
            } // namespace detail

            namespace dispatch
            {
                template <typename Tag0, typename Tag1, typename P0, typename P1, typename S>
                struct distance
                {
                };

                template <typename P0, typename P1, typename S>
                struct distance<traits::point_tag, traits::point_tag, P0, P1, S>
                {
                    // inline static auto apply = L2Distance<P0,P1,traits::Dimension<P1>::value>::apply;
                    static auto apply(const P0 &p0, const P1 &p1, S s)
                    {
                        return S::return_type(S::type::apply(p0, p1));
                    }
                };
            }

            namespace strategy
            {
                template <typename T>
                struct cartesian_distance
                {
                    T sq;
                    explicit cartesian_distance(const T &v) : sq(v) {}
                    inline operator T()
                    {
                        return std::sqrt(sq);
                    }
                };

                template <typename CS0, typename CS1, typename P0, typename P1, t_dimension Dim>
                struct strategy_distance
                {
                    // using type = void;
                    // using return_type = double;
                };

                template <typename P0, typename P1, t_dimension Dim>
                struct strategy_distance<cs::cartesian, cs::cartesian, P0, P1, Dim>
                {
                    using type = detail::L2Distance<P0, P1, Dim>;
                    using return_type = cartesian_distance<std::common_type_t<
                        coords_type_t<P0>, coords_type_t<P1>>>;
                };

                template <typename P0, typename P1>
                struct default_strategy_distance
                    : strategy_distance<
                          coords_sys_t<P0>,
                          coords_sys_t<P1>,
                          data_type_t<P0>,
                          data_type_t<P1>,
                          shape_idx::front_t<dimension_t<P0>>::value
                          >
                {
                };

            } // namespace strategy

            template <typename P0, typename P1>
            auto distance(const P0 &p0, const P1 &p1)
            {
                return dispatch::distance<
                    typename traits::tag<P0>::type,
                    typename traits::tag<P1>::type,
                    P0,
                    P1,
                    strategy::default_strategy_distance<P0, P1>>::apply(p0, p1, strategy::default_strategy_distance<P0, P1>());
            }
        }
    } /*end mpl*/
} /*end cpie*/
#endif