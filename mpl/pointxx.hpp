#ifndef CPIE_MPL_POINTXX_HPP
#define CPIE_MPL_POINTXX_HPP

#include "point.hpp"

namespace cpie
{
    namespace mpl
    {
        using point2f = mpl::point<float, mpl::cs::cartesian, 2>;
        using point3f = mpl::point<float, mpl::cs::cartesian, 3>;
        using point4f = mpl::point<float, mpl::cs::cartesian, 4>;

        using point2d = mpl::point<double, mpl::cs::cartesian, 2>;
        using point3d = mpl::point<double, mpl::cs::cartesian, 3>;
        using point4d = mpl::point<double, mpl::cs::cartesian, 4>;
    } // namespace mpl
} // namespace geo

#endif