#include "transformationT.hpp"
#include "mpl/tensor/views/expressions/transformation.hpp"
#include "mpl/tensor.hpp"

using namespace cpie::mpl;

namespace transformationT_test_data
{
    // static only-in-this-file data for testing
    static const float row_major[24] = {0, 1, 2, 3, 10, 11, 12, 13, 20, 21, 22, 23, 100, 101, 102, 103, 110, 111, 112, 113, 120, 121, 122, 123};

    using T423 = tensor<float, shape_idx::shape<4, 2, 3>>;
} // namespace transformationT_test_data

void test_transformation()
{
    std::cout << "-----test_transformation-----" << std::endl;
    using namespace transformationT_test_data;
    T423 t(row_major);
    auto f = [](auto i)
    {
        return i+2;
    };
    // std::cout << decltype(f){}(4) << std::endl;
    views::transformation<T423, decltype(f)> trans(t);
    static_assert(is_expression_v<decltype(trans)>);
    static_assert(is_const_v<decltype(trans)>);
    static_assert(is_view_v<decltype(trans)>);
    repr(trans);
}