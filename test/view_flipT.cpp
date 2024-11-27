#include "view_flipT.hpp"

#include <cassert>
#include "mpl/tensor.hpp"
#include "mpl/op_logic.hpp"

using namespace cpie::mpl;

/*
import numpy as np
A = np.arange(8).reshape((2,2,2))
A
np.flip(A, 0)
# array([[[4, 5],
#         [6, 7]],
#        [[0, 1],
#         [2, 3]]])
np.flip(A, 1)
# array([[[2, 3],
#         [0, 1]],
#        [[6, 7],
#         [4, 5]]])
np.flip(A)
# array([[[7, 6],
#         [5, 4]],
#        [[3, 2],
#         [1, 0]]])
np.flip(A, (0, 2))
# array([[[5, 4],
#         [7, 6]],
#        [[1, 0],
#         [3, 2]]])
rng = np.random.default_rng()
A = rng.normal(size=(3,4,5))
np.all(np.flip(A,2) == A[:,:,::-1,...])
*/

namespace view_flip_test_data
{
    static const int flip0[2][2][2] = {4, 5, 6, 7, 0, 1, 2, 3};
    static const int flip1[2][2][2] = {2, 3, 0, 1, 6, 7, 4, 5};
    static const int flip0_2[2][2][2] = {5, 4, 7, 6, 1, 0, 3, 2};
    static const int flip[2][2][2] = {7, 6, 5, 4, 3, 2, 1, 0};
} // namespace view_flip_test_data;

void test_view_flip()
{
    using namespace view_flip_test_data;
    using namespace operators::pipes;

    auto r = x_arange<int, 8>();
    auto s = x_reshape<2, 2, 2>(r);

    {
        auto x = x_flip<0>(s);
        assert(logic::allclose(x, flip0));
    }

    {
        auto x = s | x_flip<0>();
        assert(logic::allclose(x, flip0));
    }

    {
        auto x = x_Flip<-3>(s);
        assert(logic::allclose(x, flip0));
    }

    {
        auto x = s | x_Flip<-3>();
        assert(logic::allclose(x, flip0));
    }

    {
        auto x = x_flip<1>(s);
        assert(logic::allclose(x, flip1));
    }

    {
        auto x = s | x_flip<1>();
        assert(logic::allclose(x, flip1));
    }

    {
        auto x = x_Flip<-2>(s);
        assert(logic::allclose(x, flip1));
    }

    {
        auto x = s | x_Flip<-2>();
        assert(logic::allclose(x, flip1));
    }

    {
        auto x = x_flip<0, 2>(s);
        assert(logic::allclose(x, flip0_2));
    }

    {
        auto x = s | x_flip<0, 2>();
        assert(logic::allclose(x, flip0_2));
    }

    {
        auto x = x_Flip<-3, -1>(s);
        assert(logic::allclose(x, flip0_2));
    }

    {
        auto x = s | x_Flip<-3, -1>();
        assert(logic::allclose(x, flip0_2));
    }

    {
        auto x = x_flip(s);
        assert(logic::allclose(x, flip));
    }

    {
        auto x = s | x_flip();
        assert(logic::allclose(x, flip));
    }

    {
        auto x = s | x_flip() | x_flip() | x_flip();
        assert(logic::allclose(x, flip));
    }
}