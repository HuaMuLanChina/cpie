#include "tensor_std_arrayT.hpp"
#include <cassert>
#include <array>
#include "mpl/tensor.hpp"
#include "mpl/utls/for_range_i.hpp"

using namespace cpie::mpl;

namespace std_array_test_data
{
    std::array<float, 3> arr = {1, 2, 3};
    const std::array<float, 3> carr = {1, 2, 3};

    using T = decltype(arr);
    using CT = decltype(carr);

    static_assert(is_tensor_like_v<T>);
    static_assert(!is_const_v<T>);
    static_assert(is_contiguous_v<T>);
    static_assert(!is_view_v<T>);
    static_assert(std::is_same_v<dimension_t<T>, shape_idx::shape<3>>);
    static_assert(std::is_same_v<value_type_t<T>, float>);
} // namespace name

void test_std_arrayT()
{
    using namespace std_array_test_data;
    repr(arr);
    repr(carr);

    utls::for_range_i<3>(
        [&](auto i)
        {
            assert(get<i>(arr) == arr[i]);
        });

    utls::for_range_i<3>(
        [&](auto i)
        {
            assert(get<i>(carr) == carr[i]);
        });

    set<0>(arr, 5);
    assert(get<0>(arr) == 5);
};
