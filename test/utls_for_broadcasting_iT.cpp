#include "utls_for_broadcasting_iT.hpp"
#include "mpl/utls/for_broadcasting_i.hpp"
#include "mpl/tensor.hpp"
#include "mpl/core/shape.hpp"

using namespace cpie::mpl;

namespace for_broadcasting_iT_test_data
{
    static const float row_major[24] = {0, 1, 2, 3, 10, 11, 12, 13, 20, 21, 22, 23, 100, 101, 102, 103, 110, 111, 112, 113, 120, 121, 122, 123};
    using T243 = tensor<float, shape_idx::shape<2, 4, 3>>;
    using T3 = tensor<float, shape_idx::shape<3>>;
} // namespace tensorT_test_data

void test_for_broadcasting_i()
{
    using namespace for_broadcasting_iT_test_data;

    {
        using T0 = T243::shape;
        using T1 = T3::shape;
        std::cout << std::format("for_broadcasting_i:{}:{}", type_name<T0>, type_name<T1>) << std::endl;
        cpie::mpl::utls::for_broadcasting_i<T0, T1>(
            [&](auto... i)
            {
                return [=](auto... j)
                {
                    ((std::cout << i << ' '), ...);
                    std::cout << ":";
                    ((std::cout << j << ' '), ...);
                    std::cout << std::endl;
                };
            });
    }


    {
        using T0 = shape_idx::shape<3, 4, 5, 2>;
        using T1 = shape_idx::shape<3, 1, 1, 2>;
        std::cout << std::format("for_broadcasting_i:{}:{}", type_name<T0>, type_name<T1>) << std::endl;
        cpie::mpl::utls::for_broadcasting_i<T0, T1>(
            [&](auto... i)
            {
                return [=](auto... j)
                {
                    ((std::cout << i << ' '), ...);
                    std::cout << ":";
                    ((std::cout << j << ' '), ...);
                    std::cout << std::endl;
                };
            });
    }
}