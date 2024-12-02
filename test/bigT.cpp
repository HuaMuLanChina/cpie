#include "bigT.hpp"

#include "mpl/tensor.hpp"
#include "mpl/op_math.hpp"
#include "mpl/utls/for_broadcasting_i.hpp"

using namespace cpie;

void test_big()
{
    std::cout << "------------------test_big------------------" << std::endl;
    using shape = shape_idx::shape<35, 35>;

    using T = tensor<float, shape>;
    auto v = T{};
}