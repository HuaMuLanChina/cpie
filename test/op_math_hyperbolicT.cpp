#include "op_math_hyperbolicT.hpp"

#include <cassert>
#include "mpl/tensor.hpp"
#include "mpl/operators.hpp"
#include "mpl/op_math.hpp"
#include "mpl/op_logic.hpp"

using namespace cpie::mpl;

namespace math_hyperbolic_test_data
{
    static const double one[2] = {1, -1};
    static const double one_r[2] = {1.1752, -1.1752};
    static const bool mask[2] = {true, false};
} // namespace name

void test_math_hyperbolic()
{
    using namespace math_hyperbolic_test_data;
    using namespace operators;
    using namespace operators::pipes;

    {
        auto x = x_sinh(one);
        assert(logic::allclose(x, one_r));
    }

    {
        auto x = one | x_sinh();
        assert(logic::allclose(x, one_r));
    }

    {
        auto x = one | to_tensor();
        x | i_sinh();
        assert(logic::allclose(x, one_r));
    }

    {
        auto x = one | to_tensor();
        x | i_sinh_m(mask);
        assert(logic::allclose_m(x, one_r, mask));
    }

    {
        auto x = one | to_tensor();
        x | i_cosh();
    }

    {
        auto x = one | to_tensor();
        x | i_tanh();
    }

    {
        auto x = one | to_tensor();
        x | i_asinh();
    }

    {
        auto x = one | to_tensor();
        x | i_acosh();
    }

    {
        auto x = one | to_tensor();
        x | i_atanh();
    }
}