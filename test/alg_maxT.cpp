#include "alg_maxT.hpp"

#include <cassert>
#include "mpl/tensor.hpp"
#include "mpl/functional.hpp"
#include "malloc.h"
#include "mpl/utls/for_range_i.hpp"
#include "mpl/operation/math/max.hpp"
// #include "mpl/algorithm/accumulate.hpp"

using namespace cpie::mpl;

namespace maxT_test_data
{
    // static only-in-this-file data for testing
    static const float row_major[24] = {0, 1, 2, 3, 10, 11, 12, 13, 20, 21, 22, 23, 100, 101, 102, 103, 110, 111, 112, 113, 120, 121, 122, 123};
    static const float row_mask[24] = {0, 1, 2, 3, 0, 11, 12, 0, 20, 21, 0, 23, 0, 101, 0, 103, 0, 111, 0, 113, 0, 121, 0, 123};

    /* python:
    row_major = row_major.reshape(2,3,4)
    np.max(row_major,axis=1).flatten()
    #array([ 20,  21,  22,  23, 120, 121, 122, 123])
    */
    static const float max234_axis1[8] = {20, 21, 22, 23, 120, 121, 122, 123};

    /* python:
    row_major = row_major.reshape(2,1,3,4)
    bmask = np.array([True,False,False,False])
    np.max(row_major,where=bmask)
    #np.int64(360)
    */
    static const bool bmask[4] = {true, false, false, false};

    /* python:
    row_major = row_major.reshape(2,3,4)
    bmask = np.array([True,False,False,False])
    np.max(row_major,axis=1,where=bmask,initial=0).flatten()
    #array([ 20,   0,   0,   0, 120,   0,   0,   0])
    */
    static const float max234_axis1_mask4[8] = {20, 0, 0, 0, 120, 0, 0, 0};

    using T2134 = tensor<float, shape_idx::shape<2, 1, 3, 4>>;
    using T234 = tensor<float, shape_idx::shape<2, 3, 4>>;
    using T324 = tensor<float, shape_idx::shape<3, 2, 4>>;
} // namespace maxT_test_data

void test_max()
{
    using namespace maxT_test_data;

    std::cout << "}-----test_max-----{" << std::endl;
    {
        T2134 t2134(row_major);
        auto max_ = math::max(t2134, 0);
        assert(max_ == 123);
    }

    {
        std::cout << "----max----" << std::endl;
        float test[4] = {2, 13, 4, 6};
        auto max = math::max(test, 0);
        assert(max == 13);
    }

    // accumulate along axis
    {
        T234 t234(row_major);
        auto max = math::max<1>(t234, 0);
        std::cout << "----max,axis----" << std::endl;
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(get<i>(max) == max234_axis1[i]);
            });
    }

    {
        std::cout << "----max , axis, keepdims----" << std::endl;
        T234 t234(row_major);
        auto max = math::max<1, true>(t234, 0);
        static_assert(std::is_same_v<dimension_t<decltype(max)>, shape_idx::shape<2, 1, 4>>);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(get<i>(max) == max234_axis1[i]);
            });
    }

    {
        T234 t234(row_major);
        using result_shape = alg::accumulate_result_shape_t<T234, 1>;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        math::Max<1>(t234, r, 0);
        std::cout << "----Max , axis ,no return----" << std::endl;
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(get<i>(r) == max234_axis1[i]);
            });
    }

    {
        std::cout << "----Max , axis, no return, keepdims----" << std::endl;
        T234 t234(row_major);
        using result_shape = alg::accumulate_result_shape_t<T234, 1, true>;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        math::Max<1, true>(t234, r, 0);
        static_assert(std::is_same_v<dimension_t<decltype(r)>, shape_idx::shape<2, 1, 4>>);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(get<i>(r) == max234_axis1[i]);
            });
    }

    {
        T234 t234(row_major);
        using result_shape = alg::accumulate_result_shape_t<T234, 1>;
        using result_type = Tensor<value_type_t<T234>, result_shape>;
        float *p = (float *)malloc(sizeof(float) * shape_idx::prod_v<result_shape>);
        result_type r(p);
        math::Max<1>(t234, r, 0);
        std::cout << "----Max , axis , heap Tensor, no return----" << std::endl;
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(get<i>(r) == max234_axis1[i]);
            });
        delete p;
    }

    {
        std::cout << "----max_m----" << std::endl;
        float test[4] = {2, 13, 4, 6};
        bool mask[4] = {true, false, true, true};
        auto max = math::max_m(test, mask, 0);
        assert(max == 6);
    }

    {
        std::cout << "----max_m, initial----" << std::endl;
        float test[4] = {2, 13, 4, 6};
        bool mask[4] = {true, false, true, true};
        auto max = math::max_m(test, mask, 8);
        assert(max == 8);
    }

    {
        std::cout << "----max_m,aixs----" << std::endl;
        T234 t234(row_major);
        auto max = math::max_m<1>(t234, bmask, 0);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(get<i>(max) == max234_axis1_mask4[i]);
            });
    }

    {
        std::cout << "----max_m,aixs,keepdims----" << std::endl;
        T234 t234(row_major);
        auto max = math::max_m<1, true>(t234, bmask, 0);
        static_assert(std::is_same_v<dimension_t<decltype(max)>, shape_idx::shape<2, 1, 4>>);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(get<i>(max) == max234_axis1_mask4[i]);
            });
    }

    {
        T234 t234(row_major);
        using result_shape = alg::accumulate_result_shape_t<T234, 1>;
        using result_type = Tensor<float, result_shape>;
        float *p = (float *)malloc(sizeof(float) * shape_idx::prod_v<result_shape>);
        result_type r(p);
        math::Max_m<1>(t234, r, bmask, 0);
        std::cout << "----Max_m, axis , heap Tensor, no return----" << std::endl;
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(get<i>(r) == max234_axis1_mask4[i]);
            });
        delete p;
    }
}