#include "to_tensorT.hpp"
#include <cassert>

#include "mpl/tensor.hpp"
#include "mpl/core/slice.hpp"
#include "mpl/operators.hpp"
#include "mpl/op_logic.hpp"

using namespace cpie::mpl;

namespace to_tensorT_test_data
{
    // static only-in-this-file data for testing
    static const float row_major[24] = {0, 1, 2, 3, 10, 11, 12, 13, 20, 21, 22, 23, 100, 101, 102, 103, 110, 111, 112, 113, 120, 121, 122, 123};

    static const int i0 = 0, i1 = 1, i2 = 2, i3 = 3, i4 = 4, i5 = 5;
    static const float da0[6] = {i0, i1, i2, i3, i4, i5};
    static const float da1[6] = {i0 * 2, i1 * 2, i2 * 2, i3 * 2, i4 * 2, i5 * 2};
    static const float add[6] = {i0 * 3, i1 * 3, i2 * 3, i3 * 3, i4 * 3, i5 * 3};
    static const float sub[6] = {-i0, -i1, -i2, -i3, -i4, -i5};
    static const float div[6] = {0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f};
    static const float vv0[3] = {i0, i1, i2};

    using T6 = tensor<float, shape_idx::shape<6>>;
    using T46 = tensor<float, shape_idx::shape<4, 6>>;
    using T423 = tensor<float, shape_idx::shape<4, 2, 3>>;

    T46 test_r()
    {
        T46 t0(row_major);
        return T46{t0};
    }
} // namespace to_tensorT_test_data

void test_to_tensor()
{
    using namespace to_tensorT_test_data;
    using namespace operators::pipes;

    std::cout << "}---------test_to_tensor---------{" << std::endl;
    {
        std::cout << "}---------function return---------{" << std::endl;
        T46 t1 = test_r();
    }

    {
        T6 t0(da0);
        T6 t1(da1);
        auto x = x_binary<std::plus>(t0, t1);
        auto tx = x | to_tensor();
        assert(logic::allclose(x, tx));
        static_assert(is_contiguous_v<decltype(tx)>);
        static_assert(is_bijective_v<decltype(tx)>);
    }

    {
        T6 t0(da0);
        auto x = x_unary<std::negate>(t0);
        auto tx = x | to_tensor();
        assert(logic::allclose(x, tx));
        static_assert(is_contiguous_v<decltype(tx)>);
        static_assert(is_bijective_v<decltype(tx)>);
    }

    {
        using namespace views::shape_slc;
        T423 t423(row_major);
        using slices213 = _lranges<_lrange2<2, 4>, _lrange1<0>, _lrange2<0, 3>>;
        auto x = x_slice<slices213>(t423);
        auto tx = x | to_tensor();
        assert(logic::allclose(x, tx));
        static_assert(is_contiguous_v<decltype(tx)>);
        static_assert(is_bijective_v<decltype(tx)>);
    }
}