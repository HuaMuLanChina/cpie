#include "view_moveaxisT.hpp"
#include "mpl/tensor.hpp"

using namespace cpie::mpl;

namespace view_moveaxis_test_data
{
    static const float rows[2][3][4] = {0, 1, 2, 3, 10, 11, 12, 13, 20, 21, 22, 23, 100, 101, 102, 103, 110, 111, 112, 113, 120, 121, 122, 123};
}

void test_view_moveaxis()
{
    using namespace view_moveaxis_test_data;
    using From = shape_idx::axis_select<0, 1>;
    using To = shape_idx::axis_select<1, 2>;

    {
        // auto x = x_moveaxis<From, To>(rows);
        // repr(rows);
        // repr(x);
    }
}