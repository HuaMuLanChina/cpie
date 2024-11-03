#include "op_logic_allcloseT.hpp"
#include <cassert>
#include "mpl/tensor.hpp"
#include "mpl/operation/logic/allclose.hpp"

using namespace cpie::mpl;

//refer to https://numpy.org/doc/stable/reference/generated/numpy.allclose.html
namespace op_logic_allcloseT_test_data
{
    /*  import numpy as np
        np.allclose([1e10,1e-7], [1.00001e10,1e-8])
        #False
    */
    const static double a0[2] = {1e10, 1e-7};
    const static double a1[2] = {1.00001e10, 1e-8};

    /*  np.allclose([1e10,1e-8], [1.00001e10,1e-9])
        #True
    */
    const static double b0[2] = {1e10, 1e-8};
    const static double b1[2] = {1.00001e10, 1e-9};

    /*  np.allclose([1e10,1e-8], [1.0001e10,1e-9])
        #False
    */
    const static double c0[2] = {1e10, 1e-8};
    const static double c1[2] = {1.0001e10, 1e-9};

    /*  np.allclose([1.0, np.nan], [1.0, np.nan])
        #False
        np.allclose([1.0, np.nan], [1.0, np.nan], equal_nan=True)
        #True
    */
    const static double d0[2] = {1.0, NAN};
    const static double d1[2] = {1.0, NAN};
} // namespace name

void test_op_logic_allclose()
{
    using namespace logic;
    using namespace op_logic_allcloseT_test_data;
    std::cout << "}---------test_op_logic_allclose---------{" << std::endl;

    {
        auto x = allclose(a0, a1);
        assert(x == false);
    }

    {
        auto x = allclose(b0, b1);
        assert(x == true);
    }

    {
        auto x = allclose(c0, c1);
        assert(x == false);
    }

    {
        auto x = allclose(d0, d1);
        assert(x == false);
    }

    {
        using C = allclose_config<double, 1e-05, 1e-08, true>;
        auto x = allclose<C>(d0, d1);
        assert(x == true);
    }
};
