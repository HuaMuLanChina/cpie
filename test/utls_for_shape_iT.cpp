// #ifdef MSVC_ONLY

#include <cassert>

#include "utls_for_shape_iT.hpp"
#include "mpl/utls/for_shape_i.hpp"
#include "mpl/tensor/tensor.hpp"
#include "mpl/shape.hpp"

using namespace cpie::mpl;

namespace for_shape_i_test_data
{
    static const float row_major[24] = {0, 1, 2, 3, 10, 11, 12, 13, 20, 21, 22, 23, 100, 101, 102, 103, 110, 111, 112, 113, 120, 121, 122, 123};
    using T = cpie::mpl::tensor<float, cpie::mpl::shape_idx::shape<2, 3, 4>>;
} // namespace tensorT_test_data

void test_for_shape_i()
{
    {
        using namespace for_shape_i_test_data;
        T t(row_major);

        std::cout << "}---------test_for_shape_i---------{" << std::endl;
        utls::for_shape_i<dimension_t<T>>(
            [&](auto... i)
            {
                assert((get<i...>(t) == row_major[shape_idx::map_indices_2_linear_v<dimension_t<T>, i...>]));
                std::cout << get<i...>(t) << ":";
            });
        std::cout << std::endl;
    }

    {
        utls::for_shape_i<shape_idx::shape<3, 3, 3>, shape_idx::select<0, 0, 1>, shape_idx::select<1, 2, 1>>(
            [&](auto... i)
            {
                ((std::cout << i << ' '), ...);
                std::cout << std::endl;
            });
    }
}

// #endif// MSVC_ONLY
