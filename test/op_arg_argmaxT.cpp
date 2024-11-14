#include "op_arg_argmaxT.hpp"

#include <cassert>
#include "mpl/tensor.hpp"
#include "mpl/operation/arg/argmax.hpp"

using namespace cpie::mpl;

namespace argmaxT_test_data
{
    // static only-in-this-file data for testing
    static const float row_major[24] = {0, 103, 112, 3, 10, 11, 122, 13, 20, 21, 22, 23, 1000, 101, 102, 1, 110, 111, 2, 113, 120, 121, 12, 123};
    static const float test4[4] = {9, 2, 4, 6};
    static const float test2[2] = {9, 2};
    static const float test1[1] = {3};
    static const bool bmask[4] = {false, true, false, true};
    static const t_dimension argmax234_axis0[12] = {1, 0, 0, 0, 1, 1, 0, 1, 1, 1, 0, 1};
    static const t_dimension argmin234_axis0[12] = {0, 1, 1, 1, 0, 0, 1, 0, 0, 0, 1, 0};
    static const t_dimension argmax234_axis0_bmask[12] = {1, 0, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1};
    static const t_dimension argmin234_axis0_bmask[12] = {1, 1, 1, 1, 1, 0, 1, 0, 1, 0, 1, 0};
    static const t_dimension argmax234_axis1[8] = {2, 0, 1, 2, 0, 2, 0, 2};
    static const t_dimension argmin234_axis1[8] = {0, 1, 2, 0, 1, 0, 1, 0};
    static const t_dimension argmax234_axis1_bmask[8] = {2, 0, 2, 2, 2, 2, 2, 2};
    static const t_dimension argmin234_axis1_bmask[8] = {2, 1, 2, 0, 2, 0, 2, 0};
    static const t_dimension argmax234_axis2[6] = {2, 2, 3, 0, 3, 3};
    static const t_dimension argmin234_axis2[6] = {0, 0, 0, 3, 2, 2};
    static const t_dimension argmax234_axis2_bmask[6] = {1, 3, 3, 1, 3, 3};
    static const t_dimension argmin234_axis2_bmask[6] = {3, 1, 1, 3, 1, 1};

    using T234 = tensor<float, shape_idx::shape<2, 3, 4>>;
}

void test_argmax()
{
    using namespace argmaxT_test_data;

    {
        auto x = arg::argmax(row_major);
        assert(x == 12);
    }

    {
        auto x = arg::argmin(row_major);
        assert(x == 0);
    }

    {
        auto x = arg::argmax(test2);
        assert(x == 0);
    }

    {
        auto x = arg::argmin(test2);
        assert(x == 1);
    }

    {
        auto x = arg::argmax(test1);
        assert(x == 0);
    }

    {
        auto x = arg::argmin(test1);
        assert(x == 0);
    }

    {
        auto x = arg::argmax(test4);
        assert(x == 0);
    }

    {
        auto x = arg::argmin(test4);
        assert(x == 1);
    }

    {
        auto x = arg::argmax_m(test4, bmask);
        assert(x == 3);
    }

    {
        auto x = arg::argmin_m(test4, bmask);
        assert(x == 1);
    }

    {
        auto op = [](auto x)
        { return x > 3 && x < 100; };
        auto mask = x_unary(row_major, op);
        auto x = arg::argmax_m(row_major, mask);
        assert(x == 11);
    }

    {
        auto op = [](auto x)
        { return x > 3 && x < 100; };
        auto mask = x_unary(row_major, op);
        auto x = arg::argmin_m(row_major, mask);
        assert(x == 4);
    }

    {
        T234 t234(row_major);
        auto x = arg::argmax(t234);
        assert(x == 12);
    }

    {
        T234 t234(row_major);
        auto x = arg::argmin(t234);
        assert(x == 0);
    }

    {
        T234 t234(row_major);
        auto x = arg::argmax_m(t234, bmask);
        assert(x == 23);
    }

    {
        T234 t234(row_major);
        auto x = arg::argmin_m(t234, bmask);
        assert(x == 15);
    }

    {
        auto x = arg::argmax<0>(row_major);
        assert(_get<0>(x) == 12);
    }

    {
        auto x = arg::argmin<0>(row_major);
        assert(_get<0>(x) == 0);
    }

    {
        auto x = arg::argmax<0, true>(row_major);
        assert(_get<0>(x) == 12);
    }

    {
        auto x = arg::argmin<0, true>(row_major);
        assert(_get<0>(x) == 0);
    }

    {
        t_dimension x[1];
        arg::Argmax<0>(row_major, x);
        assert(x[0] == 12);
    }

    {
        t_dimension x[1];
        arg::Argmin<0>(row_major, x);
        assert(x[0] == 0);
    }

    {
        T234 t234(row_major);
        auto x = arg::argmax<0>(t234);
        utls::for_range_i<12>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmax234_axis0[i]);
            });
    }

    {
        T234 t234(row_major);
        auto x = arg::argmin<0>(t234);
        utls::for_range_i<12>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmin234_axis0[i]);
            });
    }

    {
        T234 t234(row_major);
        t_dimension x[3][4];
        arg::Argmax<0>(t234, x);
        utls::for_range_i<12>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmax234_axis0[i]);
            });
    }

    {
        T234 t234(row_major);
        t_dimension x[3][4];
        arg::Argmin<0>(t234, x);
        utls::for_range_i<12>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmin234_axis0[i]);
            });
    }

    {
        T234 t234(row_major);
        auto x = arg::argmax<0, true>(t234);
        utls::for_range_i<12>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmax234_axis0[i]);
            });
    }

    {
        T234 t234(row_major);
        auto x = arg::argmin<0, true>(t234);
        utls::for_range_i<12>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmin234_axis0[i]);
            });
    }

    {
        T234 t234(row_major);
        t_dimension x[1][3][4];
        arg::Argmax<0, true>(t234, x);
        utls::for_range_i<12>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmax234_axis0[i]);
            });
    }

    {
        T234 t234(row_major);
        t_dimension x[1][3][4];
        arg::Argmin<0, true>(t234, x);
        utls::for_range_i<12>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmin234_axis0[i]);
            });
    }

    {
        T234 t234(row_major);
        auto x = arg::argmax_m<0>(t234, bmask);
        utls::for_range_i<12>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmax234_axis0_bmask[i]);
            });
    }

    {
        T234 t234(row_major);
        auto x = arg::argmin_m<0>(t234, bmask);
        utls::for_range_i<12>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmin234_axis0_bmask[i]);
            });
    }

    {
        T234 t234(row_major);
        t_dimension x[3][4];
        arg::Argmax_m<0>(t234, x, bmask);
        utls::for_range_i<12>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmax234_axis0_bmask[i]);
            });
    }

    {
        T234 t234(row_major);
        t_dimension x[3][4];
        arg::Argmin_m<0>(t234, x, bmask);
        utls::for_range_i<12>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmin234_axis0_bmask[i]);
            });
    }

    {
        T234 t234(row_major);
        auto x = arg::argmax_m<0, true>(t234, bmask);
        utls::for_range_i<12>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmax234_axis0_bmask[i]);
            });
    }

    {
        T234 t234(row_major);
        auto x = arg::argmin_m<0, true>(t234, bmask);
        utls::for_range_i<12>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmin234_axis0_bmask[i]);
            });
    }

    {
        T234 t234(row_major);
        t_dimension x[1][3][4];
        arg::Argmax_m<0, true>(t234, x, bmask);
        utls::for_range_i<12>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmax234_axis0_bmask[i]);
            });
    }

    {
        T234 t234(row_major);
        t_dimension x[1][3][4];
        arg::Argmin_m<0, true>(t234, x, bmask);
        utls::for_range_i<12>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmin234_axis0_bmask[i]);
            });
    }

    {
        T234 t234(row_major);
        auto x = arg::argmax<1>(t234);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmax234_axis1[i]);
            });
    }

    {
        T234 t234(row_major);
        auto x = arg::argmin<1>(t234);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmin234_axis1[i]);
            });
    }

    {
        T234 t234(row_major);
        t_dimension x[2][4];
        arg::Argmax<1>(t234, x);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmax234_axis1[i]);
            });
    }

    {
        T234 t234(row_major);
        t_dimension x[2][4];
        arg::Argmin<1>(t234, x);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmin234_axis1[i]);
            });
    }

    {
        T234 t234(row_major);
        auto x = arg::argmax<1, true>(t234);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmax234_axis1[i]);
            });
    }

    {
        T234 t234(row_major);
        auto x = arg::argmin<1, true>(t234);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmin234_axis1[i]);
            });
    }

    {
        T234 t234(row_major);
        t_dimension x[2][1][4];
        arg::Argmax<1, true>(t234, x);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmax234_axis1[i]);
            });
    }

    {
        T234 t234(row_major);
        t_dimension x[2][1][4];
        arg::Argmin<1, true>(t234, x);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmin234_axis1[i]);
            });
    }

    {
        T234 t234(row_major);
        auto x = arg::argmax_m<1>(t234, bmask);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmax234_axis1_bmask[i]);
            });
    }

    {
        T234 t234(row_major);
        auto x = arg::argmin_m<1>(t234, bmask);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmin234_axis1_bmask[i]);
            });
    }

    {
        T234 t234(row_major);
        t_dimension x[2][4];
        arg::Argmax_m<1>(t234, x, bmask);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmax234_axis1_bmask[i]);
            });
    }

    {
        T234 t234(row_major);
        t_dimension x[2][4];
        arg::Argmin_m<1>(t234, x, bmask);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmin234_axis1_bmask[i]);
            });
    }

    {
        T234 t234(row_major);
        auto x = arg::argmax_m<1, true>(t234, bmask);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmax234_axis1_bmask[i]);
            });
    }

    {
        T234 t234(row_major);
        auto x = arg::argmin_m<1, true>(t234, bmask);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmin234_axis1_bmask[i]);
            });
    }

    {
        T234 t234(row_major);
        t_dimension x[2][1][4];
        arg::Argmax_m<1, true>(t234, x, bmask);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmax234_axis1_bmask[i]);
            });
    }

    {
        T234 t234(row_major);
        t_dimension x[2][1][4];
        arg::Argmin_m<1, true>(t234, x, bmask);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmin234_axis1_bmask[i]);
            });
    }

    {
        T234 t234(row_major);
        auto x = arg::argmax<2>(t234);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmax234_axis2[i]);
            });
    }

    {
        T234 t234(row_major);
        auto x = arg::argmin<2>(t234);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmin234_axis2[i]);
            });
    }

    {
        T234 t234(row_major);
        t_dimension x[2][3];
        arg::Argmax<2>(t234, x);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmax234_axis2[i]);
            });
    }

    {
        T234 t234(row_major);
        t_dimension x[2][3];
        arg::Argmin<2>(t234, x);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmin234_axis2[i]);
            });
    }

    {
        T234 t234(row_major);
        auto x = arg::argmax<2, true>(t234);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmax234_axis2[i]);
            });
    }

    {
        T234 t234(row_major);
        auto x = arg::argmin<2, true>(t234);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmin234_axis2[i]);
            });
    }

    {
        T234 t234(row_major);
        t_dimension x[2][3][1];
        arg::Argmax<2, true>(t234, x);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmax234_axis2[i]);
            });
    }

    {
        T234 t234(row_major);
        t_dimension x[2][3][1];
        arg::Argmin<2, true>(t234, x);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmin234_axis2[i]);
            });
    }

    {
        T234 t234(row_major);
        auto x = arg::argmax_m<2>(t234, bmask);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmax234_axis2_bmask[i]);
            });
    }

    {
        T234 t234(row_major);
        auto x = arg::argmin_m<2>(t234, bmask);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmin234_axis2_bmask[i]);
            });
    }

    {
        T234 t234(row_major);
        t_dimension x[2][3];
        arg::Argmax_m<2>(t234, x, bmask);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmax234_axis2_bmask[i]);
            });
    }

    {
        T234 t234(row_major);
        t_dimension x[2][3];
        arg::Argmin_m<2>(t234, x, bmask);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmin234_axis2_bmask[i]);
            });
    }

    {
        T234 t234(row_major);
        auto x = arg::argmax_m<2, true>(t234, bmask);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmax234_axis2_bmask[i]);
            });
    }

    {
        T234 t234(row_major);
        auto x = arg::argmin_m<2, true>(t234, bmask);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmin234_axis2_bmask[i]);
            });
    }

    {
        T234 t234(row_major);
        t_dimension x[2][3][1];
        arg::Argmax_m<2, true>(t234, x, bmask);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmax234_axis2_bmask[i]);
            });
    }

    {
        T234 t234(row_major);
        t_dimension x[2][3][1];
        arg::Argmin_m<2, true>(t234, x, bmask);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == argmin234_axis2_bmask[i]);
            });
    }
    // big mask broadcasting
    {
        auto op = [](auto x)
        { return x > 100; };
        auto mask = x_unary(row_major, op);
        auto mask234 = x_reshape<shape_idx::shape<2, 3, 4>>(mask);
        auto x = arg::argmax_m(test4, mask234);
        assert(x == 2);
    }

    {
        auto op = [](auto x)
        { return x > 100; };
        auto mask = x_unary(row_major, op);
        auto mask234 = x_reshape<shape_idx::shape<2, 3, 4>>(mask);
        auto x = arg::argmin_m(test4, mask234);
        assert(x == 1);
    }
}