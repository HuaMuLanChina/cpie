#include "operator_arithmT.hpp"

#include <cassert>
#include "mpl/tensor.hpp"
#include "mpl/operators.hpp"
#include "mpl/utls/for_range_i.hpp"

using namespace cpie::mpl;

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

} // namespace name

void test_operator_arithm()
{
    using namespace operator_arithm_test_data;
    using namespace operators;
    auto l = views::to_tensor(da0);
    auto r = views::to_tensor(da1);

    auto il = views::to_tensor(int0);
    auto ir = views::to_tensor(int1);

    std::cout << "}-----test_operator_arithm-----{" << std::endl;
    
    {
        auto x = da0 + da1;
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == add[i]);
            });
    }

    {
        auto x = l + r;
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == add[i]);
            });
    }

    {
        auto x = views::to_tensor(l);
        x += r;

        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == add[i]);
            });
    }

    {
        auto x = l - r;
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == sub[i]);
            });
    }

    {
        auto x = views::to_tensor(l);
        x -= r;

        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == sub[i]);
            });
    }

    {
        auto x = l * r;
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == mul[i]);
            });
    }

    {
        auto x = views::to_tensor(l);
        x *= r;

        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == mul[i]);
            });
    }

    {
        auto x = l / r;
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == divd[i]);
            });
    }

    {
        auto x = views::to_tensor(l);
        x /= r;

        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == divd[i]);
            });
    }

    {
        auto x = ir % il;
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == mod[i]);
            });
    }

    {
        auto x = views::to_tensor(ir);
        x %= il;

        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == mod[i]);
            });
    }

    {
        auto x = -l;
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == sub[i]);
            });
    }

    {
        auto x = il << 1;
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == int1[i]);
            });
    }

    {
        auto x = views::to_tensor(il);
        x <<= 1;
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == int1[i]);
            });
    }

    {
        auto x = ir >> 1;
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == int0[i]);
            });
    }

    {
        auto x = views::to_tensor(ir);
        x >>= 1;
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(x) == int0[i]);
            });
    }
}