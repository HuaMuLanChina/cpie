#include "minT.hpp"

#include <cassert>
#include "mpl/tensor.hpp"
#include "mpl/functional.hpp"
#include "malloc.h"
#include "mpl/utls/for_range_i.hpp"
#include "mpl/algorithm/min.hpp"
// #include "mpl/algorithm/accumulate.hpp"

using namespace cpie::mpl;

namespace minT_test_data
{
    // static only-in-this-file data for testing
    static const float row_major[24] = {0, 1, 2, 3, 10, 11, 12, 13, 20, 21, 22, 23, 100, 101, 102, 103, 110, 111, 112, 113, 120, 121, 122, 123};
    static const float row_mask[24] = {0, 1, 2, 3, 0, 11, 12, 0, 20, 21, 0, 23, 0, 101, 0, 103, 0, 111, 0, 113, 0, 121, 0, 123};

    /* python:
    row_major = row_major.reshape(2,3,4)
    np.min(row_major,axis=1,initial=999).flatten()
    #array([ 0,   1,   2,   3, 100, 101, 102, 103])
    np.min(row_major,axis=1,initial=55).flatten()
    #array([ 0,  1,  2,  3, 55, 55, 55, 55])
    */
    static const float min234_axis1[8] = {0, 1, 2, 3, 100, 101, 102, 103};
    static const float min234_axis1_initial55[8] = {0,  1,  2,  3, 55, 55, 55, 55};

    /*
    np.min initial is scalar
    tensor not support by numpy
    */
    static const float initial_vars[4] = {100,99,120,88};
    static const float min234_axis1_initial_vars[8] = {0,  1,  2,  3, 100, 99, 102, 88};

    static const bool bmask[4] = {true, false, false, false};

    /* python:
    row_major = row_major.reshape(2,3,4)
    bmask = np.array([True,False,False,False])
    np.min(row_major,axis=1,where=bmask,initial=100).flatten()
    #array([   0, 100, 100, 100, 100, 100, 100, 100])
    */
    static const float min234_axis1_mask4[8] = {0, 100, 100, 100, 100, 100, 100, 100};

    using T2134 = tensor<float, shape_idx::shape<2, 1, 3, 4>>;
    using T234 = tensor<float, shape_idx::shape<2, 3, 4>>;
    using T324 = tensor<float, shape_idx::shape<3, 2, 4>>;
} // namespace minT_test_data

void test_min()
{
    using namespace minT_test_data;

    std::cout << "}-----test_min-----{" << std::endl;
    {
        T2134 t2134(row_major);
        auto min_ = alg::min(t2134, 999);
        assert(min_ == 0);
    }

    {
        std::cout << "----min----" << std::endl;
        float test[4] = {2, 13, 4, 6};
        auto min = alg::min(test, 999);
        assert(min == 2);
    }

    {
        T234 t234(row_major);
        auto min = alg::min<1>(t234, 999);
        std::cout << "----min,axis----" << std::endl;
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(get<i>(min) == min234_axis1[i]);
            });
    }

    {
        T234 t234(row_major);
        auto min = alg::min<1>(t234, 55);
        std::cout << "----min,axis,initial55----" << std::endl;
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(get<i>(min) == min234_axis1_initial55[i]);
            });
    }

    {
        T234 t234(row_major);
        auto min = alg::min<1>(t234, initial_vars);
        std::cout << "----min,axis,initial vars----" << std::endl;
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(get<i>(min) == min234_axis1_initial_vars[i]);
            });
    }

    // {
    //     std::cout << "----min , axis, keepdims----" << std::endl;
    //     T234 t234(row_major);
    //     auto min = alg::min<1, true>(t234);
    //     static_assert(std::is_same_v<dimension_t<decltype(min)>, shape_idx::shape<2, 1, 4>>);
    //     utls::for_range_i<8>(
    //         [&](auto i)
    //         {
    //             assert(get<i>(min) == min234_axis1[i]);
    //         });
    // }

    // {
    //     T234 t234(row_major);
    //     using result_shape = alg::accumulate_result_shape_t<T234, 1>;
    //     using result_type = tensor<value_type_t<T234>, result_shape>;
    //     result_type r;
    //     alg::Min<1>(t234, r);
    //     std::cout << "----Min , axis ,no return----" << std::endl;
    //     utls::for_range_i<8>(
    //         [&](auto i)
    //         {
    //             assert(get<i>(r) == min234_axis1[i]);
    //         });
    // }

    // {
    //     std::cout << "----Min , axis, no return, keepdims----" << std::endl;
    //     T234 t234(row_major);
    //     using result_shape = alg::accumulate_result_shape_t<T234, 1, true>;
    //     using result_type = tensor<value_type_t<T234>, result_shape>;
    //     result_type r;
    //     alg::Min<1, true>(t234, r);
    //     static_assert(std::is_same_v<dimension_t<decltype(r)>, shape_idx::shape<2, 1, 4>>);
    //     utls::for_range_i<8>(
    //         [&](auto i)
    //         {
    //             assert(get<i>(r) == min234_axis1[i]);
    //         });
    // }

    // {
    //     T234 t234(row_major);
    //     using result_shape = alg::accumulate_result_shape_t<T234, 1>;
    //     using result_type = Tensor<value_type_t<T234>, result_shape>;
    //     float *p = (float *)malloc(sizeof(float) * shape_idx::prod_v<result_shape>);
    //     result_type r(p);
    //     alg::Min<1>(t234, r);
    //     std::cout << "----Min , axis , heap Tensor, no return----" << std::endl;
    //     utls::for_range_i<8>(
    //         [&](auto i)
    //         {
    //             assert(get<i>(r) == min234_axis1[i]);
    //         });
    //     delete p;
    // }

    // {
    //     std::cout << "----min_m----" << std::endl;
    //     float test[4] = {2,13,4,6};
    //     bool mask[4] = {true,false,true,true};
    //     auto min = alg::min_m(test, mask);
    //     assert(min == 6);
    // }

    // {
    //     std::cout << "----min_m, initial----" << std::endl;
    //     float test[4] = {2,13,4,6};
    //     bool mask[4] = {true,false,true,true};
    //     auto min = alg::min_m(test, mask, 8);
    //     assert(min == 8);
    // }

    // {
    //     std::cout << "----min_m,aixs----" << std::endl;
    //     T234 t234(row_major);
    //     auto min = alg::min_m<1>(t234, bmask);
    //     utls::for_range_i<8>(
    //         [&](auto i)
    //         {
    //             assert(get<i>(min) == min234_axis1_mask4[i]);
    //         });
    // }

    // {
    //     std::cout << "----min_m,aixs,keepdims----" << std::endl;
    //     T234 t234(row_major);
    //     auto min = alg::min_m<1, true>(t234, bmask);
    //     static_assert(std::is_same_v<dimension_t<decltype(min)>, shape_idx::shape<2, 1, 4>>);
    //     utls::for_range_i<8>(
    //         [&](auto i)
    //         {
    //             assert(get<i>(min) == min234_axis1_mask4[i]);
    //         });
    // }

    // {
    //     T234 t234(row_major);
    //     using result_shape = alg::accumulate_result_shape_t<T234, 1>;
    //     using result_type = Tensor<float, result_shape>;
    //     float *p = (float *)malloc(sizeof(float) * shape_idx::prod_v<result_shape>);
    //     result_type r(p);
    //     alg::Min_m<1>(t234, r, bmask);
    //     std::cout << "----Min_m, axis , heap Tensor, no return----" << std::endl;
    //     utls::for_range_i<8>(
    //         [&](auto i)
    //         {
    //             assert(get<i>(r) == min234_axis1_mask4[i]);
    //         });
    //     delete p;
    // }
}