#include "operator_arithmT.hpp"

#include <cassert>
#include "mpl/tensor.hpp"
#include "mpl/operators.hpp"
#include "mpl/utls/for_range_i.hpp"
#include "mpl/op_logic.hpp"

using namespace cpie;

namespace operator_arithm_test_data
{
    static const int i0 = 1, i1 = 2, i2 = 3, i3 = 4, i4 = 5, i5 = 6;
    static const std::array<float, 6> da0 = {i0, i1, i2, i3, i4, i5};
    static const std::array<float, 6> da1 = {i0 * 2, i1 * 2, i2 * 2, i3 * 2, i4 * 2, i5 * 2};
    static const float add[6] = {i0 * 3, i1 * 3, i2 * 3, i3 * 3, i4 * 3, i5 * 3};
    static const float sub[6] = {-i0, -i1, -i2, -i3, -i4, -i5};
    static const float mul[6] = {i0 * i0 * 2, i1 *i1 * 2, i2 *i2 * 2, i3 *i3 * 2, i4 *i4 * 2, i5 *i5 * 2};
    static const float divd[6] = {0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f};
    static const int int0[6] = {i0, i1, i2, i3, i4, i5};
    static const int int1[6] = {i0 * 2, i1 * 2, i2 * 2, i3 * 2, i4 * 2, i5 * 2};
    static const int mod[6] = {0, 0, 0, 0, 0, 0};
    static const double reciprocal_a[3] = {1, 2., 3.33};
    static const double reciprocal_r[3] = {1., 0.5, 0.3003003};

} // namespace name

void test_operator_arithm()
{
    using namespace operator_arithm_test_data;
    using namespace operators;
    using namespace operators::pipes;

    auto l = to_tensor(da0);
    auto r = to_tensor(da1);

    auto il = to_tensor(int0);
    auto ir = to_tensor(int1);

    std::cout << "}-----test_operator_arithm-----{" << std::endl;

    {
        auto x = da0 + da1;
        assert(logic::all(x == add));
    }

    {
        auto x = da0 + da1 + da0 - da0;
        assert(logic::all(x == add));
    }

    // { tempary failed test
    //     auto x = da0 + (da1 | to_tensor());
    //     std::cout << sizeof(x) << std::endl;
    //     assert(logic::all(x == add));
    // }

    {
        auto x = l + r;
        assert(logic::all(x == add));
    }

    {
        auto x = to_tensor(l);
        x += r;

        assert(logic::all(x == add));
    }

    {
        auto x = l - r;
        assert(logic::all(x == sub));
    }

    {
        auto x = to_tensor(l);
        x -= r;

        assert(logic::all(x == sub));
    }

    {
        auto x = l * r;
        assert(logic::all(x == mul));
    }

    {
        auto x = l * 3;
        assert(logic::all(x == add));
    }

    {
        auto x = to_tensor(l);
        x *= r;

        assert(logic::all(x == mul));
    }

    {
        auto x = l / r;
        assert(logic::all(x == divd));
    }

    {
        auto x = to_tensor(l);
        x /= r;

        assert(logic::all(x == divd));
    }

    {
        auto x = ir % il;
        assert(logic::all(x == mod));
    }

    {
        auto x = to_tensor(ir);
        x %= il;

        assert(logic::all(x == mod));
    }

    {
        auto x = -l;
        assert(logic::all(x == sub));
    }

    {
        auto x = il << 1;
        assert(logic::all(x == int1));
    }

    {
        auto x = to_tensor(il);
        x <<= 1;
        assert(logic::all(x == int1));
    }

    {
        auto x = ir >> 1;
        assert(logic::all(x == int0));
    }

    {
        auto x = to_tensor(ir);
        x >>= 1;
        assert(logic::all(x == int0));
    }

    {
        auto x = reciprocal_a | x_reciprocal();
        assert(logic::allclose(x, reciprocal_r));
    }
}