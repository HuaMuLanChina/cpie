#include "concatenateT.hpp"
#include "mpl/tensor.hpp"

using namespace cpie::mpl;

namespace concatenateT_test_data
{
    // static only-in-this-file data for testing

    static const int i0 = 0, i1 = 1, i2 = 2, i3 = 3, i4 = 4, i5 = 5;
    static const float da0[6] = {i0, i1, i2, i3, i4, i5};
    static const float da1[6] = {i0 * 2, i1 * 2, i2 * 2, i3 * 2, i4 * 2, i5 * 2};
    static const float add[6] = {i0 * 3, i1 * 3, i2 * 3, i3 * 3, i4 * 3, i5 * 3};
    
    using T213 = shape_idx::shape<2,1,3>;
    using T233 = shape_idx::shape<2,3,3>;
    static_assert(std::is_same_v<shape_idx::shape<2,4,3>, shape_idx::view_concatenate_result_shape_t<T213,T233,1>>);
} // namespace concatenateT_test_data

void test_concatenate()
{}