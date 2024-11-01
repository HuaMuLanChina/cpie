#include "math_linalg_normT.hpp"

#include <cassert>
#include "mpl/tensor.hpp"
#include "mpl/math.hpp"
#include "mpl/operation/linalg/norm.hpp"

using namespace cpie::mpl;

namespace math_linalg_normT_test_data
{
    const static float test0[3] = {0.5, 0.4, 0.9};
}

void test_math_alg_norm()
{
    using namespace math_linalg_normT_test_data;
    using namespace math::linalg;
    {
        auto x = norm<ord<2>>(test0);
    }

    {
        auto d = x_arange<int, -4, 5>();
        // repr(d);
        auto d33 = x_reshape<3, 3>(d);
        // repr(d33);
        {
            auto x = norm<2>(d);
        }
        {
            auto x = norm<fro>(d33);
            assert(x == 7);
        }
    }
}