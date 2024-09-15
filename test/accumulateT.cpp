#include <cassert>
#include "accumulateT.hpp"

#include "mpl/tensor.hpp"
#include "mpl/alg.hpp"
#include "mpl/functional.hpp"

using namespace cpie::mpl;

namespace accumulateT_test_data
{
    // static only-in-this-file data for testing
    static const float row_major[24] = {0, 1, 2, 3, 10, 11, 12, 13, 20, 21, 22, 23, 100, 101, 102, 103, 110, 111, 112, 113, 120, 121, 122, 123};
    static const float max_len[24] = {0, 1, 2, 3, 10, 11, 12, 13, 20, 21, 22, 23, 100, 101, 102, 103, 110, 111, 112, 1133, 120, 121, 122, 12347};
    static const float sum = 1476;

    using T2134 = tensor<float, shape_idx::shape<2, 1, 3, 4>>;
    using T213 = tensor<float, shape_idx::shape<2, 1, 3>>;
    using T3 = tensor<float, shape_idx::shape<3>>;
    using T1 = tensor<float, shape_idx::shape<1>>;
    using TD1 = tensor<double, shape_idx::shape<1>>;

} // namespace accumulateT_test_data

void test_accumulate()
{
    using namespace accumulateT_test_data;

    {
        T2134 t2134(row_major);
        auto sum = alg::accumulate<std::plus>(t2134);
        assert(sum == 1476);
    }

    {
        T2134 t2134(row_major);
        auto sum = alg::accumulate<std::plus>(t2134, 6);
        assert(sum == 1476 + 6);
    }

    {
        T2134 t2134(max_len);
        auto sum = alg::accumulate<functional::binary::acc_max_format_str_len>(t2134);
        assert(sum == 12347);
    }
}