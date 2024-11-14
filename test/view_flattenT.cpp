#include "view_flattenT.hpp"

#include <cassert>
#include "mpl/tensor.hpp"
#include "malloc.h"
#include "mpl/utls/for_range_i.hpp"

using namespace cpie::mpl;

namespace flattenT_test_data
{
    // static only-in-this-file data for testing
    static const float row_major[24] = {0, 1, 2, 3, 10, 11, 12, 13, 20, 21, 22, 23, 100, 101, 102, 103, 110, 111, 112, 113, 120, 121, 122, 123};
    static const float rows[2][3][4] = {0, 1, 2, 3, 10, 11, 12, 13, 20, 21, 22, 23, 100, 101, 102, 103, 110, 111, 112, 113, 120, 121, 122, 123};
    using T2134 = tensor<float, shape_idx::shape<2, 1, 3, 4>>;
    using T234 = tensor<float, shape_idx::shape<2, 3, 4>>;
    using T324 = tensor<float, shape_idx::shape<3, 2, 4>>;
} // namespace flattenT_test_data

void test_flatten()
{
    using namespace flattenT_test_data;
    std::cout << "}-----test_flatten-----{" << std::endl;

    {
        auto f2134 = x_flatten(rows);
        static_assert(std::is_same_v<dimension_t<decltype(f2134)>, shape_idx::shape<24>>);
        utls::for_range_i<24>(
            [&](auto i)
            {
                assert(_get<i>(f2134) == row_major[i]);
            });
    }

    {
        T2134 t(row_major);
        auto f2134 = v_flatten(t);
        utls::for_range_i<24>(
            [&](auto i)
            {
                assert(_get<i>(f2134) == row_major[i]);
            });

        _set<12>(f2134, 3);
        assert(_get<12>(f2134) == 3);
    }

    {
        T234 t(row_major);
        auto f234 = v_flatten(t);
        utls::for_range_i<24>(
            [&](auto i)
            {
                assert(_get<i>(f234) == row_major[i]);
            });
    }

    {
        T324 t(row_major);
        auto f324 = v_flatten(t);
        utls::for_range_i<24>(
            [&](auto i)
            {
                assert(_get<i>(f324) == row_major[i]);
            });
    }
}