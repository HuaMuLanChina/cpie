#include "op_math_arithmT.hpp"

#include <cassert>
#include "mpl/tensor.hpp"
#include "mpl/op_math.hpp"
#include "mpl/op_logic.hpp"

using namespace cpie;

namespace op_math_arithm_test_data
{
    static const double reciprocal_a[3] = {1, 2., 3.33};
    static const double reciprocal_r[3] = {1., 0.5, 0.3003003};
    /*
    np.heaviside([-1.5, 0, 2.0], 0.5)
    #array([ 0. ,  0.5,  1. ])
    np.heaviside([-1.5, 0, 2.0], 1)
    #array([ 0.,  1.,  1.])
    */

    static const double heaviside_a[3] = {-1.5, 0, 2.0};
    static const double heaviside_a_r[3] = {0., 0.5, 1.};
    static const double heaviside_b[3] = {-1.5, 0, 2.0};
    static const double heaviside_b_r[3] = {0., 1., 1.};

} // namespace op_math_arithm_test_data

void test_op_math_arithm()
{
    using namespace op_math_arithm_test_data;
    using namespace operators;
    using namespace operators::pipes;

    {
        auto x = reciprocal_a | x_reciprocal();
        assert(logic::allclose(x, reciprocal_r));
    }

    {
        auto x = x_heaviside(heaviside_a, 0.5);
        assert(logic::allclose(x, heaviside_a_r));
    }

    {
        auto x = x_heaviside(heaviside_b, 1);
        assert(logic::allclose(x, heaviside_b_r));
    }
}