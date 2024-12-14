#include "exp_broadcast_toT.hpp"

#include <cassert>
#include "mpl/tensor.hpp"
#include "mpl/operators.hpp"
#include "mpl/op_logic.hpp"

using namespace cpie;

namespace exp_broadcast_to_test_data
{
    static const int i0 = 0, i1 = 1, i2 = 2, i3 = 3, i4 = 4, i5 = 5;
    static const float a[2][3] = {i0, i1, i2, i3, i4, i5};
    static const float a323[3][2][3] = {i0, i1, i2, i3, i4, i5, i0, i1, i2, i3, i4, i5, i0, i1, i2, i3, i4, i5};
    static const float b[2][1][3] = {i0, i1, i2, i3, i4, i5};
    static const float b213[2][2][3] = {i0, i1, i2, i0, i1, i2, i3, i4, i5, i3, i4, i5};
} // namespace test

void test_exp_broadcast_to()
{
    using namespace exp_broadcast_to_test_data;
    using namespace operators;
    using namespace operators::pipes;

    {
        auto x = x_broadcast_to<shape_idx::shape<3, 2, 3>>(a);
        assert(logic::all(x == a323));
    }

    {
        auto x = a | x_broadcast_to<shape_idx::shape<3, 2, 3>>();
        assert(logic::all(x == a323));
    }

    {
        auto x = x_broadcast_to<shape_idx::shape<2, 2, 3>>(b);
        assert(logic::all(x == b213));
    }

    {
        auto x = b | x_broadcast_to<shape_idx::shape<2, 2, 3>>();
        assert(logic::all(x == b213));
    }
}
