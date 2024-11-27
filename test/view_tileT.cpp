#include "view_tileT.hpp"

#include <cassert>
#include "mpl/tensor.hpp"
#include "mpl/op_logic.hpp"

/*
import numpy as np
a = np.array([0, 1, 2])
np.tile(a, 2)
#array([0, 1, 2, 0, 1, 2])
np.tile(a, (2, 2))
# array([[0, 1, 2, 0, 1, 2],
#        [0, 1, 2, 0, 1, 2]])
np.tile(a, (2, 1, 2))
# array([[[0, 1, 2, 0, 1, 2]],
#        [[0, 1, 2, 0, 1, 2]]])

b = np.array([[1, 2], [3, 4]])
np.tile(b, 2)
# array([[1, 2, 1, 2],
#        [3, 4, 3, 4]])
np.tile(b, (2, 1))
# array([[1, 2],
#        [3, 4],
#        [1, 2],
#        [3, 4]])

c = np.array([1,2,3,4])
np.tile(c,(4,1))

# array([[1, 2, 3, 4],
#        [1, 2, 3, 4],
#        [1, 2, 3, 4],
#        [1, 2, 3, 4]])
*/

using namespace cpie::mpl;

namespace view_tile_test_data
{
    static const t_dimension tilea2[6] = {0, 1, 2, 0, 1, 2};
    static const t_dimension tilea2_2[2][6] = {0, 1, 2, 0, 1, 2, 0, 1, 2, 0, 1, 2};
    static const t_dimension tilea2_1_2[2][1][6] = {0, 1, 2, 0, 1, 2, 0, 1, 2, 0, 1, 2};

    static const t_dimension b[2][2] = {1, 2, 3, 4};
    static const t_dimension tileb2[2][4] = {1, 2, 1, 2, 3, 4, 3, 4};
    static const t_dimension tileb2_1[4][2] = {1, 2, 3, 4, 1, 2, 3, 4};

    static const t_dimension c[4] = {1, 2, 3, 4};
    static const t_dimension tilec4_1[4][4] = {1, 2, 3, 4, 1, 2, 3, 4, 1, 2, 3, 4, 1, 2, 3, 4};
} // namespace view_tile_test_data

void test_view_tile()
{
    using namespace view_tile_test_data;
    using namespace operators::pipes;

    auto a = x_arange<t_dimension, 3>() | to_tensor();

    {
        auto x = x_tile<2>(a);
        assert(logic::allclose(x, tilea2));
    }

    {
        auto x = a | x_tile<2>();
        assert(logic::allclose(x, tilea2));
    }

    {
        auto x = x_tile<2, 2>(a);
        assert(logic::allclose(x, tilea2_2));
    }

    {
        auto x = a | x_tile<2, 2>();
        assert(logic::allclose(x, tilea2_2));
    }

    {
        auto x = x_tile<2, 1, 2>(a);
        assert(logic::allclose(x, tilea2_1_2));
    }

    {
        auto x = a | x_tile<2, 1, 2>();
        assert(logic::allclose(x, tilea2_1_2));
    }

    {
        auto x = x_tile<2>(b);
        assert(logic::allclose(x, tileb2));
    }

    {
        auto x = b | x_tile<2>();
        assert(logic::allclose(x, tileb2));
    }

    {
        auto x = x_tile<2, 1>(b);
        assert(logic::allclose(x, tileb2_1));
    }

    {
        auto x = b | x_tile<2, 1>();
        assert(logic::allclose(x, tileb2_1));
    }

    {
        auto x = x_tile<4, 1>(c);
        assert(logic::allclose(x, tilec4_1));
    }

    {
        auto x = c | x_tile<4, 1>();
        assert(logic::allclose(x, tilec4_1));
    }
}