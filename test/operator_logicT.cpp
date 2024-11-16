#include "operator_logicT.hpp"

#include <cassert>
#include "mpl/tensor.hpp"
#include "mpl/operators.hpp"
#include "mpl/utls/for_range_i.hpp"

using namespace cpie::mpl;

namespace operator_logic_test_data
{
    static const std::array<int, 6> booltestables = {0, 1, 0, 1, 0, 1};
    static const std::array<bool, 6> bools = {false, true, false, true, false, true};
    static const std::array<int, 6> _inot = {1, 0, 1, 0, 1, 0};
    static const std::array<bool, 6> _not = {true, false, true, false, true, false};

    // compars
    static const std::array<float, 6> _booltestables = {0, 2, 0, 2, 0, 2};
    static const std::array<float, 6> between = {1, 1, 1, 1, 1, 1};

    using T6 = tensor<float, shape_idx::shape<6>>;
    static const T6 bt = T6{_booltestables};
    static const T6 bet = T6{between};

} // namespace name

void test_operator_logic()
{
    using namespace operator_logic_test_data;
    using namespace operators;
    std::cout << "}-----test_operator_logic-----{" << std::endl;

    {
        auto x = !booltestables;
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(static_cast<int>(_get<i>(x)) == _inot[i]);
                assert(_get<i>(x) == _not[i]);
            });
    }

    {
        auto x = booltestables && _inot;
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == false);
            });
    }

    {
        auto x = booltestables || _inot;
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == true);
            });
    }

    // compare
    {
        auto x = bt == bet;
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == false);
            });
    }

    {
        auto x = booltestables == bools;
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == true);
            });
    }

    {
        auto x = _booltestables == bools;
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == _not[i]);
            });
    }

    {
        auto x = _booltestables != bools;
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == bools[i]);
            });
    }

    {
        auto x = bt != bet;
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == true);
            });
    }

    {
        // c++ compare first;
        auto x = _booltestables != between;
        assert(x == true);
    }

    {
        auto x = x_not_equal(_booltestables, between);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == true);
            });
    }

    {
        // c++ compare first;
        auto x = _booltestables != _booltestables;
        assert(x == false);
    }

    {
        auto x = x_not_equal(_booltestables, _booltestables);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == false);
            });
    }

    {
        auto x = _booltestables > between;
        assert(x == false);
    }

    {
        auto x = bt > bet;
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == bools[i]);
            });
    }

    {
        auto x = x_greater(_booltestables, between);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == bools[i]);
            });
    }

    {
        auto x = _booltestables >= between;
        assert(x == false);
    }

    {
        auto x = bt >= bet;
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == bools[i]);
            });
    }

    {
        auto x = x_greater_equal(_booltestables, between);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == bools[i]);
            });
    }

    {
        auto x = _booltestables >= _booltestables;
        assert(x == true);
    }

    {
        auto x = bt >= bt;
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == true);
            });
    }

    {
        auto x = x_greater_equal(_booltestables, _booltestables);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == true);
            });
    }

    {
        auto x = _booltestables < between;
        assert(x == true);
    }

    {
        auto x = bt < bet;
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == _not[i]);
            });
    }

    {
        auto x = x_less(_booltestables, between);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == _not[i]);
            });
    }

    {
        auto x = _booltestables <= between;
        assert(x == true);
    }

    {
        auto x = bt <= bet;
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == _not[i]);
            });
    }

    {
        auto x = x_less_equal(_booltestables, between);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == _not[i]);
            });
    }

    {
        auto x = _booltestables <= _booltestables;
        assert(x == true);
    }

    {
        auto x = bt <= bt;
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == true);
            });
    }

    {
        auto x = x_less_equal(_booltestables, _booltestables);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == true);
            });
    }
}