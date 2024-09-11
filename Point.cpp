
#include "Point.hpp"

namespace cpie
{
    template class mpl::point<float, mpl::cs::cartesian, 2>;
    template class mpl::point<float, mpl::cs::cartesian, 3>;

    template class mpl::point<double, mpl::cs::cartesian, 2>;
    template class mpl::point<double, mpl::cs::cartesian, 3>;
} // namespace geo

