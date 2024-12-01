#include "op_logic_boolsT.hpp"

#include <cassert>
#include "mpl/tensor.hpp"
#include "mpl/operators.hpp"
#include "mpl/operation/logic/compares.hpp"
#include "mpl/operation/logic/all.hpp"

using namespace cpie;

namespace op_logic_bools_test_data
{
    static const bool a[4] = {true, false, false, false};
    static const bool b[4] = {false, false, true, true};
    static const bool _and[4] = {false, false, false, false};
    static const bool _or[4] = {true, false, true, true};
    static const bool _nota[4] = {false, true, true, true};
    static const bool _xor[4] = {true, false, true, true};
    static const double isclose_a[2] = {1e10, 1e-7};
    static const double isclose_b[2] = {1.00001e10, 1e-8};
    static const bool isclose_r[2] = {true, false};
} // namespace op_logic_compars_test_data

void test_op_logic_bools()
{
    using namespace op_logic_bools_test_data;
    using namespace operators;
    using namespace operators::pipes;

    {
        auto x = x_logical_and(a, b);
        assert(logic::all(x == _and));
    }

    {
        auto x = x_logical_and(a, true);
        assert(logic::all(x == a));
    }

    {
        auto x = a | x_logical_and(b);
        assert(logic::all(x == _and));
    }

    {
        auto x = a | x_logical_not() | x_logical_not() | x_logical_and(b);
        assert(logic::all(x == _and));
    }

    {
        auto x = x_logical_or(a, b);
        assert(logic::all(x == _or));
    }

    {
        auto x = a | x_logical_or(b);
        assert(logic::all(x == _or));
    }

    {
        auto x = x_logical_xor(a, b);
        assert(logic::all(x == _xor));
    }

    {
        auto x = a | x_logical_xor(b);
        assert(logic::all(x == _xor));
    }

    {
        auto x = x_logical_not(a);
        assert(logic::all(x == _nota));
    }

    {
        auto x = a | x_logical_not();
        assert(logic::all(x == _nota));
    }

    {
        auto x = a | to_tensor();
        x | i_logical_not();
        assert(logic::all(x == _nota));
    }

    {
        auto x = x_isclose(isclose_a, isclose_b);
        assert(logic::all(x == isclose_r));
    }
}