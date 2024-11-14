#include "tensor_vecT.hpp"
#include <iostream>
#include <format>
#include <cassert>
#include "mpl/tensor.hpp"
#include "mpl/operation/linalg/vec.hpp"
#include "mpl/utls/for_range_i.hpp"

using namespace cpie::mpl;

namespace data_vec
{
    const float a[] = {0, 1, 2, 3};
    const float b[] = {4, 5, 6, 7};
    const float aDotb = 38;
    const float a3crossb3[] = {-4, 8, -4};
    const float a2corssb2 = -4;
} // namespace data_vec
void test_vec()
{
    using TF = std::integral_constant<float, 1.0f>;
    auto zero = TF{};
    std::cout << std::format("zero:{}", float()) << std::endl;
    {
        using namespace data_vec;
        auto d = linalg::dot(a, b);
        assert(d == aDotb);

        float aa[] = {a[0], a[1], a[2]};
        float bb[] = {b[0], b[1], b[2]};
        auto c3 = linalg::cross(aa, bb);
        std::cout << get_type_name(c3) << std::endl;
        utls::for_range_i<3>(
            [&](auto i)
            {
                assert(_get<i>(c3) == a3crossb3[i]);
            });

        float aaa[] = {a[0], a[1]};
        float bbb[] = {b[0], b[1]};
        auto c2 = linalg::cross(aaa, bbb);
        std::cout << get_type_name(c2) << std::endl;
        assert(c2 == a2corssb2);
    }
 
}