#ifndef CPIE_MPL_POINT_HPP
#define CPIE_MPL_POINT_HPP

#include "tensor/point.hpp"

namespace cpie
{
    namespace mpl
    {
        using point2f = mpl::point<float, 2>;
        using point3f = mpl::point<float, 3>;
        using point4f = mpl::point<float, 4>;

        using point2d = mpl::point<double, 2>;
        using point3d = mpl::point<double, 3>;
        using point4d = mpl::point<double, 4>;
    } // namespace mpl
} // namespace geo

#endif