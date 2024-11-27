#include "view_repeatT.hpp"

#include <cassert>
#include "mpl/tensor.hpp"
#include "mpl/op_logic.hpp"

using namespace cpie::mpl;

/*
import numpy as np
np.repeat(3, 4)
#array([3, 3, 3, 3])
x = np.array([[1,2],[3,4]])
np.repeat(x, 2)
#array([1, 1, 2, 2, 3, 3, 4, 4])
np.repeat(x, 3, axis=1)
#array([[1, 1, 1, 2, 2, 2],
#       [3, 3, 3, 4, 4, 4]])
np.repeat(x, [1, 2], axis=0)
# array([[1, 2],
#        [3, 4],
#        [3, 4]])
*/

namespace view_repeat_test_data
{
    static const int repeat4[4] = {3, 3, 3, 3};
    static const int repeat2_for2x2[8] = {1, 1, 2, 2, 3, 3, 4, 4};
    static const int repeat3_axis1[2][6] = {1, 1, 1, 2, 2, 2, 3, 3, 3, 4, 4, 4};
    static const int repeat1_2_axis0[3][2] = {1, 2, 3, 4, 3, 4};
}

void test_view_repeat()
{
    using namespace view_repeat_test_data;
    using namespace operators::pipes;

    auto range = x_arange<int, 1, 5>();
    auto arr22 = x_reshape<2, 2>(range);

    {
        int v = 3;
        auto x = x_repeat<0, 4>(v);
        assert(logic::allclose(x, repeat4));
    }

    {
        int v = 3;
        auto x = v | x_repeat<0, 4>();
        assert(logic::allclose(x, repeat4));
    }

    {
        auto f = x_flatten(arr22);
        auto x = x_repeat<0, 2>(f);
        assert(logic::allclose(x, repeat2_for2x2));
    }

    {
        auto x = x_repeat<1, 3>(arr22);
        static_assert(std::is_same_v<shape_idx::shape<2, 6>, dimension_t<decltype(x)>>);
        assert(logic::allclose(x, repeat3_axis1));
    }

    {
        auto x = arr22 | x_repeat<1, 3>();
        static_assert(std::is_same_v<shape_idx::shape<2, 6>, dimension_t<decltype(x)>>);
        assert(logic::allclose(x, repeat3_axis1));
    }

    {
        auto _x = arr22 | to_tensor();
        auto x = _x | v_repeat<1, 3>();
        static_assert(std::is_same_v<shape_idx::shape<2, 6>, dimension_t<decltype(x)>>);
        assert(logic::allclose(x, repeat3_axis1));
    }

    {
        auto x = x_Repeat<-1, 3>(arr22);
        static_assert(std::is_same_v<shape_idx::shape<2, 6>, dimension_t<decltype(x)>>);
        assert(logic::allclose(x, repeat3_axis1));
    }

    {
        auto x = arr22 | x_Repeat<-1, 3>();
        static_assert(std::is_same_v<shape_idx::shape<2, 6>, dimension_t<decltype(x)>>);
        assert(logic::allclose(x, repeat3_axis1));
    }

    {
        auto x = x_repeat<0, 1, 2>(arr22);
        static_assert(std::is_same_v<shape_idx::shape<3, 2>, dimension_t<decltype(x)>>);
        assert(logic::allclose(x, repeat1_2_axis0));
    }

    {
        auto x = x_Repeat<-2, 1, 2>(arr22);
        static_assert(std::is_same_v<shape_idx::shape<3, 2>, dimension_t<decltype(x)>>);
        assert(logic::allclose(x, repeat1_2_axis0));
    }

    {
        auto x = arr22 | x_Repeat<-2, 1, 2>();
        static_assert(std::is_same_v<shape_idx::shape<3, 2>, dimension_t<decltype(x)>>);
        assert(logic::allclose(x, repeat1_2_axis0));
    }

    {
        auto _x = arr22 | to_tensor();
        auto x = _x | x_Repeat<-2, 1, 2>();
        static_assert(std::is_same_v<shape_idx::shape<3, 2>, dimension_t<decltype(x)>>);
        assert(logic::allclose(x, repeat1_2_axis0));
    }
}