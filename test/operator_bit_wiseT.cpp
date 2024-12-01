#include "operator_bit_wiseT.hpp"

#include <cassert>
#include "mpl/tensor.hpp"
#include "mpl/operators.hpp"
#include "mpl/utls/for_range_i.hpp"

using namespace cpie;

namespace operator_bit_wise_test_data
{
    // bit-wise refer to https://en.cppreference.com/w/cpp/language/operator_arithmetic   Built-in bitwise logic operators
    static const std::uint16_t mask = 0x00f0;
    static const std::uint32_t x0 = 0x12345678;
    static const std::uint32_t x1 = x0 | mask;
    static const std::uint32_t x2 = x0 & ~mask;
    static const std::uint32_t x3 = x0 & mask;
    static const std::uint32_t x4 = x0 ^ mask;
    static const std::uint32_t x5 = ~x0;
    using T4 = tensor<std::uint32_t, shape_idx::shape<2, 2>>;

} // namespace name

void test_operator_bit_wise()
{
    using namespace operator_bit_wise_test_data;
    using namespace operators;
    using namespace operators::pipes;

    auto bit_l = T4{x0};

    std::cout << "}-----test_operator_bit_wise-----{" << std::endl;

    {
        // x1 = x0 | mask
        auto x = x_bitwise_or(bit_l, mask);
        utls::for_range_i<4>(
            [&](auto i)
            {
                assert(get<i>(x) == x1);
            });
    }

    {
        // x1 = x0 | mask
        auto x = bit_l | x_bitwise_or(mask);
        utls::for_range_i<4>(
            [&](auto i)
            {
                assert(get<i>(x) == x1);
            });
    }

    {
        // x1 = x0 | mask
        auto x = bit_l | mask;
        utls::for_range_i<4>(
            [&](auto i)
            {
                assert(get<i>(x) == x1);
            });
    }

    {
        // x1 = x0 | mask
        auto x = to_tensor(bit_l);
        x |= mask;
        utls::for_range_i<4>(
            [&](auto i)
            {
                assert(get<i>(x) == x1);
            });
    }

    {
        // x1 = x0 | mask
        auto x = to_tensor(bit_l);
        i_bitwise_or(x, mask);
        utls::for_range_i<4>(
            [&](auto i)
            {
                assert(get<i>(x) == x1);
            });
    }

    {
        // x1 = x0 | mask
        auto x = to_tensor(bit_l);
        x | i_bitwise_or(mask);
        utls::for_range_i<4>(
            [&](auto i)
            {
                assert(get<i>(x) == x1);
            });
    }

    {
        // x2 = x0 & ~mask;
        auto x = bit_l & ~mask;
        utls::for_range_i<4>(
            [&](auto i)
            {
                assert(get<i>(x) == x2);
            });
    }

    {
        // x2 = x0 & ~mask;
        auto x = to_tensor(bit_l);
        x &= ~mask;
        utls::for_range_i<4>(
            [&](auto i)
            {
                assert(get<i>(x) == x2);
            });
    }

    {
        // x3 = x0 & mask
        auto x = bit_l & mask;
        utls::for_range_i<4>(
            [&](auto i)
            {
                assert(get<i>(x) == x3);
            });
    }

    {
        // x3 = x0 & mask
        auto x = to_tensor(bit_l);
        x &= mask;
        utls::for_range_i<4>(
            [&](auto i)
            {
                assert(get<i>(x) == x3);
            });
    }

    {
        // x4 = x0 ^ mask
        auto x = bit_l ^ mask;
        utls::for_range_i<4>(
            [&](auto i)
            {
                assert(get<i>(x) == x4);
            });
    }

    {
        // x4 = x0 ^ mask
        auto x = to_tensor(bit_l);
        x ^= mask;
        utls::for_range_i<4>(
            [&](auto i)
            {
                assert(get<i>(x) == x4);
            });
    }

    {
        // x5 = ~x0
        auto x = ~bit_l;
        utls::for_range_i<4>(
            [&](auto i)
            {
                assert(get<i>(x) == x5);
            });
    }
}