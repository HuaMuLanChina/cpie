#include "op_logic_comparsT.hpp"
#include <cassert>
#include "mpl/tensor.hpp"
#include "mpl/operators.hpp"
#include "mpl/operation/logic/compares.hpp"
#include "mpl/operation/logic/all.hpp"

using namespace cpie;

namespace op_logic_compars_test_data
{
    static const float a[4] = {2, 3, 4, 6};
    static const float b[4] = {2, 4, 3, 2};
    static const bool equal[4] = {true, false, false, false};
    static const bool gt[4] = {false, false, true, true};
    static const bool gteq[4] = {true, false, true, true};
    static const bool noteq[4] = {false, true, true, true};
} // namespace op_logic_compars_test_data

void test_op_logic_compars()
{
    using namespace op_logic_compars_test_data;
    using namespace operators;
    using namespace operators::pipes;

    {
        auto x = x_equal(a, b);
        assert(logic::all(x == equal));
    }

    {
        auto x = a | x_equal(b);
        assert(logic::all(x == equal));
    }

    {
        auto x = a | x_greater(b);
        assert(logic::all(x == gt));
    }

    {
        auto x = a | x_isgreater(b);
        assert(logic::all(x == gt));
    }

    {
        auto x = b | x_less(a);
        assert(logic::all(x == gt));
    }

    {
        auto x = b | x_isless(a);
        assert(logic::all(x == gt));
    }

    {
        auto x = a | x_isgreater(b);
        assert(logic::all(x == gt));
    }

    {
        auto x = a | x_greater_equal(b);
        assert(logic::all(x == gteq));
    }

    {
        auto x = a | x_isgreaterequal(b);
        assert(logic::all(x == gteq));
    }

    {
        auto x = b | x_less_equal(a);
        assert(logic::all(x == gteq));
    }

    {
        auto x = b | x_islessequal(a);
        assert(logic::all(x == gteq));
    }

    {
        auto x = b | x_islessgreater(a);
        assert(logic::all(x == noteq));
    }
}