#include <cassert>
#include "accumulateT.hpp"

#include "mpl/tensor.hpp"
#include "mpl/math.hpp"

using namespace cpie::mpl;

namespace accumulateT_test_data
{
    // static only-in-this-file data for testing
    static const float row_major[24] = {0, 1, 2, 3, 10, 11, 12, 13, 20, 21, 22, 23, 100, 101, 102, 103, 110, 111, 112, 113, 120, 121, 122, 123};
    static const float sum = 1476;
    static const int i0 = 0, i1 = 1, i2 = 2, i3 = 3, i4 = 4, i5 = 5;
    static const float da0[6] = {i0, i1, i2, i3, i4, i5};
    static const float da1[6] = {i0 * 2, i1 * 2, i2 * 2, i3 * 2, i4 * 2, i5 * 2};
    static const float add[6] = {i0 * 3, i1 * 3, i2 * 3, i3 * 3, i4 * 3, i5 * 3};
    static const float sub[6] = {-i0, -i1, -i2, -i3, -i4, -i5};
    static const float div[6] = {0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f};
    static const float vv0[3] = {i0, i1, i2};

    using T2134 = tensor<float, shape_idx::shape<2, 1, 3, 4>>;
    using T213 = tensor<float, shape_idx::shape<2, 1, 3>>;
    using T3 = tensor<float, shape_idx::shape<3>>;
    using T1 = tensor<float, shape_idx::shape<1>>;
    using TD1 = tensor<double, shape_idx::shape<1>>;

} // namespace accumulateT_test_data

void test_accumulate()
{
    using namespace accumulateT_test_data;
    T2134 t2134(row_major);

    {
        auto sum = math::accumulate<std::plus>(t2134);
        assert(sum == 1476);
    }

    {
        auto sum = math::accumulate<std::plus>(t2134,6);
        assert(sum == 1476+6);
    }
}