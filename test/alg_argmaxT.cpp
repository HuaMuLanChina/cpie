#include "alg_argmaxT.hpp"

#include <cassert>
#include "mpl/tensor.hpp"
#include "mpl/alg.hpp"

using namespace cpie::mpl;

namespace argmaxT_test_data
{
    // static only-in-this-file data for testing
    static const float row_major[24] = {0, 103, 112, 3, 10, 11, 122, 13, 20, 21, 22, 23, 1000, 101, 102, 1, 110, 111, 2, 113, 120, 121, 12, 123};
    static const float test2[2] = {9, 2};
    static const float test1[1] = {3};
    static const t_dimension argmax234_axis0[12] = {1, 0, 0, 0, 1, 1, 0, 1, 1, 1, 0, 1};
    static const t_dimension argmax234_axis1[8] = {2,0,1,2,0,2,0,2};

    using T234 = tensor<float, shape_idx::shape<2, 3, 4>>;
}

void test_argmax()
{
    using namespace argmaxT_test_data;

    {
        auto x = alg::argmax(row_major);
        assert(x == 12);
    }

    {
        auto x = alg::argmax(test2);
        assert(x == 0);
    }

    {
        auto x = alg::argmax(test1);
        assert(x == 0);
    }

    {
        auto op = [](auto x)
        { return x > 3 && x < 100; };
        auto mask = x_unary(row_major, op);
        auto x = alg::argmax_m(row_major, mask);
        assert(x == 11);
    }

    {
        T234 t234(row_major);
        auto x = alg::argmax(t234);
        assert(x == 12);
    }

    {
        auto x = alg::argmax<0>(row_major);
    }

    {
        T234 t234(row_major);
        auto x = alg::argmax<0>(t234);
        utls::for_range_i<12>(
            [&](auto i)
            {
                assert(get<i>(x) == argmax234_axis0[i]);
            });
    }

    {
        T234 t234(row_major);
        auto x = alg::argmax<1>(t234);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(get<i>(x) == argmax234_axis1[i]);
            });
    }
}