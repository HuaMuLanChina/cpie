#include "view_subT.hpp"

#include "mpl/tensor.hpp"
#include "mpl/utls/for_range_i.hpp"

using namespace cpie::mpl;

namespace view_subT_test_data
{
    // static only-in-this-file data for testing
    static const float row_major[24] = {0, 1, 2, 3, 10, 11, 12, 13, 20, 21, 22, 23, 100, 101, 102, 103, 110, 111, 112, 113, 120, 121, 122, 123};

    using T2134 = tensor<float, shape_idx::shape<2, 1, 3, 4>>;
    using T234 = tensor<float, shape_idx::shape<2, 3, 4>>;
    using T324 = tensor<float, shape_idx::shape<3, 2, 4>>;
    using T24 = tensor<float, shape_idx::shape<2, 4>>;
} // namespace view_subT_test_data

void test_view_sub()
{
    using namespace view_subT_test_data;
    {
        T2134 t(row_major);
        auto sub = v_sub<1,0>(t);
        repr(t);
        repr(sub);
    }
}