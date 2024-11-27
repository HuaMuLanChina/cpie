#include "exp_unaryT.hpp"
#include <cassert>

#include "mpl/tensor.hpp"
#include "mpl/op_logic.hpp"
#include "mpl/operators.hpp"

using namespace cpie::mpl;

namespace exp_unaryT_test_data
{
    // static only-in-this-file data for testing
    static const float row_major[24] = {0, 1, 2, 3, 10, 11, 12, 13, 20, 21, 22, 23, 100, 101, 102, 103, 110, 111, 112, 113, 120, 121, 122, 123};

    static const int i0 = 0, i1 = 1, i2 = 2, i3 = 3, i4 = 4, i5 = 5;
    static const float da0[6] = {i0, i1, i2, i3, i4, i5};
    static const float da1[6] = {i0 * 2, i1 * 2, i2 * 2, i3 * 2, i4 * 2, i5 * 2};
    static const float add[6] = {i0 * 3, i1 * 3, i2 * 3, i3 * 3, i4 * 3, i5 * 3};
    static const float neg[6] = {-i0, -i1, -i2, -i3, -i4, -i5};

} // namespace exp_unaryT_test_data

void test_exp_unary()
{
    using namespace exp_unaryT_test_data;
    using namespace operators::pipes;
    using namespace operators;

    std::cout << "}---------test_exp_unary---------{" << std::endl;

    {
        auto n = x_unary(da0, std::negate<float>{});
        assert(logic::allclose(n, neg));
    }

    {
        auto n = x_unary(x_unary(da0, std::negate<float>{}), std::negate<float>{}); // nesting
        assert(logic::all(n == da0));
    }

    {
        auto n = da0 | x_unary(std::negate<float>{});
        assert(logic::allclose(n, neg));
    }

    {
        auto n = x_unary<std::negate>(da0);
        assert(logic::allclose(n, neg));
    }

    {
        auto n = da0 | x_unary<std::negate>() | x_unary<std::negate>(); // nesting
        assert(logic::all(n == da0));
    }

    {
        auto n = da0 | x_unary<std::negate>();
        assert(logic::allclose(n, neg));
    }
}