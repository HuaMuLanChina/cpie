#ifndef PIE_GEOMETRY_HPP
#define PIE_GEOMETRY_HPP

#include "mpl/point.hpp"

namespace cpie
{
    using Point2f = mpl::point<float, mpl::cs::cartesian, 2>;
    using Point3f = mpl::point<float, mpl::cs::cartesian, 3>;
    using Point4f = mpl::point<float, mpl::cs::cartesian, 4>;

    using Point2d = mpl::point<double, mpl::cs::cartesian, 2>;
    using Point3d = mpl::point<double, mpl::cs::cartesian, 3>;
    using Point4d = mpl::point<double, mpl::cs::cartesian, 4>;
    
} // namespace geo



#endif
