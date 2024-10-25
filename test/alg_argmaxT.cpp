#include "alg_argmaxT.hpp"

#include <cassert>
#include "mpl/tensor.hpp"
#include "mpl/alg.hpp"

using namespace cpie::mpl;

namespace argmaxT_test_data
{
    // static only-in-this-file data for testing
    static const float row_major[24] = {0, 1, 2, 3, 10, 11, 12, 13, 20, 21, 22, 23, 1000, 101, 102, 103, 110, 111, 112, 113, 120, 121, 122, 123};
    static const t_dimension maxIdx = 12;
}

void test_argmax()
{
    using namespace argmaxT_test_data;

    {
        auto x = alg::argmax(row_major);
        assert(x == 12);
    }

    {
        auto op = [](auto x)
        { return x > 3 && x < 100; };
        auto mask = x_unary(row_major, op);
        auto x = alg::argmax_m(row_major, mask);
        assert(x == 11);
    }
}