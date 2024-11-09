#include "op_linalg_normT.hpp"

#include <cassert>
#include "mpl/tensor.hpp"
#include "mpl/op_math.hpp"
#include "mpl/operation/linalg/norm.hpp"

using namespace cpie::mpl;

// refer to https://numpy.org/doc/stable/reference/generated/numpy.linalg.norm.html
namespace math_linalg_normT_test_data
{
    /*
        import numpy as np
        from numpy import linalg as LA
        a = np.arange(9) - 4
        a
        #array([-4, -3, -2, ...,  2,  3,  4])
        b = a.reshape((3, 3))
        b
        array([ [ -4, -3, -2 ],
                [ -1, 0, 1 ],
                [ 2, 3, 4 ] ])

        LA.norm(a)
        7.745966692414834

        LA.norm(b)
        7.745966692414834

        LA.norm(b, 'fro')
        7.745966692414834

        LA.norm(a, np.inf)
        4.0

        LA.norm(b, np.inf)
        9.0

        LA.norm(a, -np.inf)
        0.0

        LA.norm(b, -np.inf)
        2.0
    */
    const static double norm_a = 7.745966692414834;

    const static double norm_a_INF = 4.0;
    const static double norm_b_INF = 9.0;

    const static double norm_a_inf = 0.0;
    const static double norm_b_inf = 2.0;

    /*
    LA.norm(a, 1)
    20.0

    LA.norm(b, 1)
    7.0

    LA.norm(a, -1)
    0 not -4.6566128774142013e-010 in doc

    LA.norm(b, -1)
    6.0

    LA.norm(a, 2)
    7.745966692414834

    LA.norm(b, 2)
    7.3484692283495345
    */

    const static double norm_a_ord_1 = 20.0;
    const static double norm_b_ord_1 = 7.0;
    const static double norm_a_ord_n1 = 0.0;
    const static double norm_b_ord_n1 = 6.0;
    const static double norm_a_ord_2 = 7.745966692414834;
    const static double norm_b_ord_2 = 7.3484692283495345;// no svd yet

}

void test_math_alg_norm()
{
    using namespace math_linalg_normT_test_data;
    using namespace linalg;
    auto a = x_arange<int, -4, 5>();
    auto b = x_reshape<3, 3>(a);

    //LA.norm(a)
    {
        auto x = norm<2>(a);
        assert(x == norm_a);
    }

    //LA.norm(b)
    {
        auto x = norm<fro>(b);// no svd yet
        assert(x == norm_a);
    }

    //LA.norm(b, 'fro')
    {
        auto x = norm<fro>(b);
        assert(x == norm_a);
    }

    //LA.norm(a, np.inf)
    {
        auto x = norm<INF>(a);
        assert(x == norm_a_INF);
    }

    //LA.norm(b, np.inf)
    {
        auto x = norm<INF>(b);
        assert(x == norm_b_INF);
    }

    //LA.norm(a, -np.inf)
    {
        auto x = norm<inf>(a);
        assert(x == norm_a_inf);
    }

    //LA.norm(b, -np.inf)
    {
        auto x = norm<inf>(b);
        assert(x == norm_b_inf);
    }

    //LA.norm(a, 1)
    {
        auto x = norm<1>(a);
        assert(x == norm_a_ord_1);
    }

    //LA.norm(b, 1)
    {
        auto x = norm<1>(b);
        assert(x == norm_b_ord_1);
    }

    //LA.norm(a, -1)
    {
        auto x = norm<-1>(a);
        // repr(x);
        assert(x == norm_a_ord_n1);
    }

    //LA.norm(b, -1)
    {
        auto x = norm<-1>(b);
        // repr(x);
        assert(x == norm_b_ord_n1);
    }

    //LA.norm(a, 2)
    {
        auto x = norm<2>(a);
        // repr(x);
        assert(x == norm_a_ord_2);
    }

    //LA.norm(b, 2)// no svd yet
    // {
    //     auto x = norm<2>(b);
    //     // repr(x);
    //     assert(x == norm_b_ord_2);
    // }
}