#include "op_arithmT.hpp"
#include <cassert>
#include "mpl/tensor.hpp"
#include "mpl/op_math.hpp"
#include "mpl/op_logic.hpp"
#include "mpl/operators.hpp"

using namespace cpie::mpl;

namespace op_arithm_test_data
{
    static const int i0 = 1, i1 = 2, i2 = 3, i3 = 4, i4 = 5, i5 = 6;
    static const std::array<float, 6> da0 = {i0, i1, i2, i3, i4, i5};
    static const std::array<float, 6> da1 = {i0 * 2, i1 * 2, i2 * 2, i3 * 2, i4 * 2, i5 * 2};
    static const float add[6] = {i0 * 3, i1 * 3, i2 * 3, i3 * 3, i4 * 3, i5 * 3};
    static const float sub[6] = {-i0, -i1, -i2, -i3, -i4, -i5};
    static const bool mask[6] = {true, false, true, false, true, false};

    static const float fmod_x[4] = {5.1, -5.1, 5.1, -5.1};
    static const float fmod_y[4] = {3, 3, -3, -3};
    static const float fmod_r[4] = {2.1, -2.1, 2.1, -2.1};

    static const int gcd_x[6] = {2 * 2 * 3, 6, 6, -6, 24, -24};
    static const int gcd_y[6] = {2 * 3 * 3, 10, -10, 10, 24, 24};
    static const int gcd_r[6] = {2 * 3, 2, 2, 2, 24, 24};

} // namespace op_arithm_test_data

void test_op_arithm()
{
    using namespace op_arithm_test_data;
    using namespace operators;
    using namespace operators::pipes;

    {
        auto x = x_add(da0, da1);
        assert(logic::all(x == add));
    }

    {
        auto x = x_add(da0, x_add(da0, da0));
        assert(logic::all(x == add));
    }

    {
        auto x = da0 | x_add(da1);
        assert(logic::all(x == add));
    }

    {
        auto x = da0 | x_add(da0) | x_add(da0);
        assert(logic::all(x == add));
    }

    {
        auto x = x_negative(da0);
        assert(logic::all(x == sub));
    }

    {
        auto x = x_negative(x_negative(da0));
        assert(logic::all(x == da0));
    }

    {
        auto x = da0 | x_negative() | x_negative();
        assert(logic::all(x == da0));
    }

    {
        auto x = da0 | to_tensor();
        x | i_negative_m(mask) | i_negative_m(mask);
        assert(logic::all_m(x == da0, mask));
    }

    {
        auto x = da0 | to_tensor();
        i_add(x, da1);
        assert(logic::all(x == add));
    }

    {
        auto x = da0 | to_tensor();
        i_add(x, da1 | to_tensor()); // tempary
        assert(logic::all(x == add));
    }

    {
        auto x = da0 | to_tensor();
        x | i_add(da0 | to_tensor()) | i_add(da0 | to_tensor()); // nesting and tempary
        assert(logic::all(x == add));
    }

    {
        auto x = da0 | to_tensor();
        x | i_add_m(da0 | to_tensor(), mask) | i_add_m(da0 | to_tensor(), mask); // nesting and tempary and mask
        assert(logic::all_m(x == add, mask));
    }

    {
        auto x = da0 | x_fabs();
    }

    {
        auto x = x_fmod(fmod_x, fmod_y);
        assert(logic::allclose(x, fmod_r));
    }

    {
        auto x = x_gcd(gcd_x, gcd_y);
        assert(logic::all(x == gcd_r));
    }

    {
        auto x = gcd_x | x_gcd(gcd_y);
        assert(logic::all(x == gcd_r));
    }
}