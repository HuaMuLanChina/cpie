#include "anyT.hpp"
#include <cassert>
#include "mpl/tensor.hpp"
#include "mpl/functional.hpp"
#include "malloc.h"
#include "mpl/utls/for_range_i.hpp"
#include "mpl/algorithm/any.hpp"

using namespace cpie::mpl;

namespace anyT_test_data
{
    // static only-in-this-file data for testing
    static const float row_major[24] = {0, 1, 2, 3, 10, 11, 12, 13, 20, 21, 22, 23, 100, 101, 102, 103, 110, 111, 112, 113, 120, 121, 122, 123};
    static const float row_mask[24] = {0, 1, 2, 3, 0, 11, 12, 0, 20, 21, 0, 23, 0, 101, 0, 103, 0, 111, 0, 113, 0, 121, 0, 123};
    static const float max_len[24] = {0, 1, 2, 3, 10, 11, 12, 13, 20, 21, 22, 23, 100, 101, 102, 103, 110, 111, 112, 1133, 120, 121, 122, 12347};
    static const float sum = 1476;

    /* python:
    row_major = row_major.reshape(2,3,4)
    np.sum(row_major,axis=1).flatten()
    #array([ 30,  33,  36,  39, 330, 333, 336, 339])
    */
    static const float sum234_axis1[8] = {30, 33, 36, 39, 330, 333, 336, 339};

    /* python:
    a = [0, 1, 2, 3, 10, 11, 12, 13, 20, 21, 22, 23, 100, 101, 102, 103, 110, 111, 112, 113, 120, 121, 122, 123]
    m = [0, 1, 2, 3, 0, 11, 12, 0, 20, 21, 0, 23, 0, 101, 0, 103, 0, 111, 0, 113, 0, 121, 0, 123]
    sum([a[i] for i in np.arange(len(a)) if m[i] > 0])
    */
    static const float msum = 765;
    /* python:
    aa = a.reshape(2,1,3,4)
    bmask = np.array([True,False,False,False])
    np.sum(aa,where=bmask)
    #np.int64(360)
    */
    static const bool bmask[4] = {true, false, false, false};
    static const float bmsum = 360;

    /* python:
    aa = aa.reshape(2,3,4)
    bmask = np.array([True,False,False,False])
    np.sum(aa,axis=1,where=bmask).flatten()
    #array([ 30,   0,   0,   0, 330,   0,   0,   0])
    */
    static const float sum234_axis1_mask4[8] = {30, 0, 0, 0, 330, 0, 0, 0};

    /* python:
    Booleans = (row_mask>0).reshape(2,3,4)
    aa = aa.reshape(2,3,4)
    np.sum(aa,axis=1,where=Booleans).flatten()
    #array([ 20,  33,  14,  26,   0, 333,   0, 339])
    */
    static const float sum234_axis1_mask24[8] = {20, 33, 14, 26, 0, 333, 0, 339};

    /* python:
    Booleans = (row_mask>0).reshape(2,3,4)
    np.any(Booleans,axis=1,where=bmask).flatten()
    #array([ True, False, False, False, False, False, False, False])
    */
    static const bool any234_axis1_mask4[8] = {true, false, false, false, false, false, false, false};

    /* python:
    np.all(Booleans,axis=1,where=bmask).flatten()
    #array([False,  True,  True,  True, False,  True,  True,  True])
    */
    static const bool all234_axis1_mask4[8] = {false, true, true, true, false, true, true, true};

    /* python:
    Booleans = (row_mask>0).reshape(3,2,4)
    t24 = np.array([1, 2, 3, 4, 1, 2, 3, 4]).reshape(2,4)
    b  = Booleans[0,:,:]
    np.sum(t24,axis=1,where=b).flatten()
    #array([9, 5])
    */
    static const float sum324_axis1_mask24[2] = {9, 5};

    /* python:
    Booleans = (row_mask>0).reshape(2,3,4)
    np.any(Booleans,axis=1).flatten()
    #array([ True,  True,  True,  True, False,  True, False,  True])
    */
    static const bool any234_axis1[8] = {true, true, true, true, false, true, false, true};
    /* python:
    np.all(Booleans,axis=1).flatten()
    #array([ False,  True, False, False, False,  True, False,  True])
    */
    static const bool all234_axis1[8] = {false, true, false, false, false, true, false, true};

    using T2134 = tensor<float, shape_idx::shape<2, 1, 3, 4>>;
    using T234 = tensor<float, shape_idx::shape<2, 3, 4>>;
    using T324 = tensor<float, shape_idx::shape<3, 2, 4>>;
    using T24 = tensor<float, shape_idx::shape<2, 4>>;
} // namespace anyT_test_data

void test_any()
{
    using namespace anyT_test_data;
    std::cout << "}-----test_any-----{" << std::endl;

    // any
    {
        std::cout << "----any----" << std::endl;
        auto any = alg::any(bmask);
        assert(any == true);
    }

    // any_m
    {
        std::cout << "----any_m----" << std::endl;
        float t[4] = {false, true, true, true};
        auto any = alg::any_m(t, bmask);
        assert(any == false);
    }

    {
        std::cout << "----any,aixs----" << std::endl;
        T234 m234(row_mask);
        auto f = [](auto i)
        {
            return i > 0;
        };
        views::transformation<T234, decltype(f)> Booleans(m234);
        auto any = alg::any<1>(Booleans);
        static_assert(std::is_same_v<dimension_t<decltype(any)>, shape_idx::shape<2, 4>>);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(get<i>(any) == any234_axis1[i]);
            });
    }

    {
        std::cout << "----any_m,aixs----" << std::endl;
        T234 m234(row_mask);
        auto f = [](auto i)
        {
            return i > 0;
        };
        views::transformation<T234, decltype(f)> Booleans(m234);
        auto any = alg::any_m<1>(Booleans, bmask);
        static_assert(std::is_same_v<dimension_t<decltype(any)>, shape_idx::shape<2, 4>>);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(get<i>(any) == any234_axis1_mask4[i]);
            });
    }

    {
        std::cout << "----any,aixs,keepdims----" << std::endl;
        T234 m234(row_mask);
        auto f = [](auto i)
        {
            return i > 0;
        };
        views::transformation<T234, decltype(f)> Booleans(m234);
        auto any = alg::any<1, true>(Booleans);
        static_assert(std::is_same_v<dimension_t<decltype(any)>, shape_idx::shape<2, 1, 4>>);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(get<i>(any) == any234_axis1[i]);
            });
    }

    {
        std::cout << "----any_m,aixs,keepdims----" << std::endl;
        T234 m234(row_mask);
        auto f = [](auto i)
        {
            return i > 0;
        };
        views::transformation<T234, decltype(f)> Booleans(m234);
        auto any = alg::any_m<1, true>(Booleans, bmask);
        static_assert(std::is_same_v<dimension_t<decltype(any)>, shape_idx::shape<2, 1, 4>>);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(get<i>(any) == any234_axis1_mask4[i]);
            });
    }

    // accumulate along axis use heap Tensor no return
    {
        T234 m234(row_mask);
        auto f = [](auto i)
        {
            return i > 0;
        };
        views::transformation<T234, decltype(f)> Booleans(m234);
        using result_shape = alg::accumulate_result_shape_t<T234, 1>;
        using result_type = Tensor<bool, result_shape>;
        bool *p = (bool *)malloc(sizeof(bool) * shape_idx::prod_v<result_shape>);
        result_type r(p);
        alg::Any<1>(Booleans, r);
        std::cout << "----Any, axis , heap Tensor, no return----" << std::endl;
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(get<i>(r) == any234_axis1[i]);
            });
        delete p;
    }

    // accumulate along axis use heap Tensor no return
    {
        T234 m234(row_mask);
        auto f = [](auto i)
        {
            return i > 0;
        };
        views::transformation<T234, decltype(f)> Booleans(m234);
        using result_shape = alg::accumulate_result_shape_t<T234, 1>;
        using result_type = Tensor<bool, result_shape>;
        bool *p = (bool *)malloc(sizeof(bool) * shape_idx::prod_v<result_shape>);
        result_type r(p);
        alg::Any_m<1>(Booleans, r, bmask);
        std::cout << "----Any_m, axis , heap Tensor, no return----" << std::endl;
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(get<i>(r) == any234_axis1_mask4[i]);
            });
        delete p;
    }
}

