#include "view_moveaxisT.hpp"

#include <cassert>
#include "mpl/tensor.hpp"
#include "mpl/utls/for_range_i.hpp"

using namespace cpie::mpl;

namespace view_moveaxis_test_data
{
    static const float rows[2][3][4] = {0, 1, 2, 3, 10, 11, 12, 13, 20, 21, 22, 23, 100, 101, 102, 103, 110, 111, 112, 113, 120, 121, 122, 123};
}

void test_view_moveaxis()
{
    using namespace view_moveaxis_test_data;
    using From = shape_idx::axis_select<0, 1>;
    using To = shape_idx::axis_select<1, 2>;
    using moved_shape = shape_idx::shape<4,2,3>;
    const float moved[4][2][3] = {0, 10, 20, 100, 110, 120, 1, 11, 21, 101, 111, 121, 2,
                                  12, 22, 102, 112, 122, 3, 13, 23, 103, 113, 123};

    {
        auto x = x_moveaxis<From, To>(rows);
        utls::for_shape_i<moved_shape>(
            [&](auto... i)
            {
                using sel = shape_idx::select<i...>;
                assert(_get<sel>(x) == _get<sel>(moved));
            }
        );
        using T = decltype(x);
        static_assert(std::is_same_v<dimension_t<T>, moved_shape>);
    }
}