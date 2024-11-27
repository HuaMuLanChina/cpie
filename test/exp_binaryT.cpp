#include "exp_binaryT.hpp"
#include <cassert>

#include "mpl/tensor.hpp"
#include "mpl/utls/for_range_i.hpp"
#include "mpl/op_logic.hpp"
#include "mpl/operators.hpp"

using namespace cpie::mpl;

namespace exp_binaryT_test_data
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

    using T46 = tensor<float, shape_idx::shape<4, 6>>;

    T46 test_r()
    {
        T46 t0(row_major);
        return T46{t0};
    }
} // namespace exp_binaryT_test_data

void test_exp_binary()
{
    using namespace exp_binaryT_test_data;
    using namespace operators::pipes;
    using namespace operators;
    std::cout << "}---------test_exp_binary---------{" << std::endl;

    { // views::binary<decltype(da0), decltype(da1), std::plus<float>> add(da0, da1);
        auto bin = x_binary(da0, da1, std::plus<float>{});
        assert(logic::all(bin == add));
    }

    { // nesting
        auto bin = x_binary(x_binary(da0, da1, std::plus<float>{}), da1, std::minus<float>{});
        assert(logic::all(bin == da0));
    }

    { // nesting
        auto bin = da0 | x_binary<std::plus>(da1) | x_binary<std::minus>(da1);
        assert(logic::all(bin == da0));
    }

    {
        auto bin = da0 | x_binary(da1, std::plus<float>{});
        assert(logic::all(bin == add));
    }

    {
        auto bin = x_binary<std::plus>(da0, da1);
        assert(logic::all(bin == add));
    }

    {
        auto bin = da0 | x_binary<std::plus>(da1);
        assert(logic::all(bin == add));
    }

    {
        auto bin = x_binary<std::minus>(da0, da1);
        assert(logic::all(bin == sub));
    }

    {
        auto bin = da0 | x_binary<std::minus>(da1);
        assert(logic::all(bin == sub));
    }

    {
        std::cout << "----x_binary,broadcasting,scalar----" << std::endl;
        auto bin = x_binary<std::plus>(da0, 4);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(get<i>(bin) == da0[i] + 4);
            });
    }

    {
        std::cout << "----x_binary,broadcasting,scalar----" << std::endl;
        auto bin = da0 | x_binary<std::plus>(4);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(get<i>(bin) == da0[i] + 4);
            });
    }

    {
        std::cout << "----x_binary,broadcasting----" << std::endl;
        T46 t(row_major);
        auto bin = x_binary<std::plus>(t, da0);
        utls::for_range_i<24>(
            [&](auto i)
            {
                assert(get<i>(bin) == row_major[i] + da0[i % 6]);
            });
    }

    {
        std::cout << "----x_binary,broadcasting----" << std::endl;
        T46 t(row_major);
        auto bin = t | x_binary<std::plus>(da0);
        utls::for_range_i<24>(
            [&](auto i)
            {
                assert(get<i>(bin) == row_major[i] + da0[i % 6]);
            });
    }
}