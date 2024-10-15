#include <cassert>
#include "accumulateT.hpp"

#include "mpl/tensor.hpp"
#include "mpl/alg.hpp"
#include "mpl/functional.hpp"
#include "malloc.h"
#include "mpl/utls/for_range_i.hpp"

using namespace cpie::mpl;

namespace accumulateT_test_data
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
    static const float sum234_axis1[8] = {30,  33,  36,  39, 330, 333, 336, 339};

    /* python:
    a = [0, 1, 2, 3, 10, 11, 12, 13, 20, 21, 22, 23, 100, 101, 102, 103, 110, 111, 112, 113, 120, 121, 122, 123]
    m = [0, 1, 2, 3, 0, 11, 12, 0, 20, 21, 0, 23, 0, 101, 0, 103, 0, 111, 0, 113, 0, 121, 0, 123]
    sum([a[i] for i in np.arange(len(a)) if m[i] > 0])
    */
    static const float msum = 765;
    /* python:
    aa = a.reshape(2,1,3,4)
    bm = np.array([True,False,False,False])
    np.sum(aa,where=bm)
    #np.int64(360)
    */
    static const bool bmask[4] = {true, false, false, false};
    static const float bmsum = 360;

    /* python:
    Booleans = (row_mask>0).reshape(2,3,4)
    np.any(Booleans,axis=1)
    #array([[ True,  True,  True,  True],
    #       [False,  True, False,  True]])
    */
    static const  bool any234_axis1[8] = {true,  true,  true,  true, false,  true, false,  true};

    using T2134 = tensor<float, shape_idx::shape<2, 1, 3, 4>>;
    using T234 = tensor<float, shape_idx::shape<2, 3, 4>>;
    using T324 = tensor<float, shape_idx::shape<3, 2, 4>>;
    using T24 = tensor<float, shape_idx::shape<2, 4>>;
} // namespace accumulateT_test_data

void test_accumulate()
{
    using namespace accumulateT_test_data;

    {
        T2134 t2134(row_major);
        auto sum = alg::accumulate<std::plus>(t2134);
        assert(sum == 1476);
    }

    {
        T2134 t2134(row_major);
        T2134 m2134(row_mask);
        auto f = [](auto i)
        {
            return i > 0;
        };
        views::transformation<T2134, decltype(f)> m(m2134);
        auto sum = alg::accumulate_m<std::plus>(t2134, m);
        std::cout << "----accumulate with mask----" << std::endl;
        repr(m);
        assert(sum == msum);
    }

    {
        T2134 t2134(row_major);
        auto sum = alg::accumulate_m<std::plus>(t2134, bmask);
        std::cout << "----accumulate with mask brodcasting ----" << std::endl;
        repr(bmask);
        assert(sum == bmsum);
    }
    // accumulate with initial value
    {
        T2134 t2134(row_major);
        auto sum = alg::accumulate<std::plus>(t2134, 6);
        assert(sum == 1476 + 6);
    }

    // find max string length when converting to string use std::format
    {
        T2134 t2134(max_len);
        auto sum = alg::accumulate<functional::binary::acc_max_format_str_len>(t2134);
        assert(sum == max_len[23]);
    }

    // accumulate along axis
    {
        T234 t234(row_major);
        auto sum = alg::accumulate<1, std::plus>(t234);
        std::cout << "----accumulate along axis----" << std::endl;
        repr(t234);
        repr(sum);
    }

    // accumulate along axis keepdims
    {
        T234 t234(row_major);
        auto sum = alg::accumulate<1, std::plus, true>(t234);
        std::cout << "----accumulate along axis keepdims----" << std::endl;
        repr(t234);
        repr(sum);
    }

    // accumulate along axis using mask
    {
        T234 t234(row_major);
        auto sum = alg::accumulate_m<1, std::plus>(t234, bmask);
        std::cout << "----accumulate along axis using mask----" << std::endl;
        repr(bmask);
        repr(t234);
        repr(sum);
    }

    // accumulate along axis no return
    {
        T234 t234(row_major);
        using result_shape = alg::accumulate_result_shape_t<T234, 1>;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        alg::Accumulate<1, std::plus>(t234, r);
        std::cout << "----accumulate along axis no return----" << std::endl;
        repr(t234);
        repr(r);
    }

    // accumulate along axis no return
    {
        T234 t234(row_major);
        using result_shape = alg::accumulate_result_shape_t<T234, 1, true>;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        alg::Accumulate<1, std::plus, true>(t234, r);
        std::cout << "----accumulate along axis, no return, keepdims----" << std::endl;
        repr(t234);
        repr(r);
    }

    // accumulate along axis using mask no return
    {
        T234 t234(row_major);
        T234 m234(row_mask);
        auto f = [](auto i)
        {
            return i > 0;
        };
        views::transformation<T234, decltype(f)> m(m234);
        using result_shape = alg::accumulate_result_shape_t<T234, 1>;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        alg::Accumulate_m<1, std::plus>(t234, r, m);
        std::cout << "----accumulate along axis , mask , no return----" << std::endl;
        repr(m);
        repr(t234);
        repr(r);
    }

    // accumulate along axis using mask no return
    {
        T24 t24({1, 2, 3, 4, 1, 2, 3, 4});
        T324 m324(row_mask);
        auto f = [](auto i)
        {
            return i > 0;
        };
        views::transformation<T324, decltype(f)> m(m324);
        using result_shape = alg::accumulate_result_shape_t<T24, 1>;
        std::cout << "result_shape" << type_name<result_shape> << std::endl;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        alg::Accumulate_m<1, std::plus>(t24, r, m);
        std::cout << "----accumulate along axis , big mask ,no return----" << std::endl;
        repr(m);
        repr(t24);
        repr(r);
    }

    // accumulate along axis using mask no return
    {
        T24 t24({1, 2, 3, 4, 1, 2, 3, 4});
        T324 m324(row_mask);
        auto f = [](auto i)
        {
            return i > 0;
        };
        views::transformation<T324, decltype(f)> m(m324);
        using result_shape = alg::accumulate_result_shape_t<T24, 1, true>;
        std::cout << "result_shape" << type_name<result_shape> << std::endl;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        alg::Accumulate_m<1, std::plus, true>(t24, r, m);
        std::cout << "----accumulate along axis , big mask ,no return, keepdims----" << std::endl;
        repr(m);
        repr(t24);
        repr(r);
    }

    // accumulate along axis use heap Tensor no return
    {
        T234 t234(row_major);
        using result_shape = alg::accumulate_result_shape_t<T234, 1>;
        using result_type = Tensor<value_type_t<T234>, result_shape>;
        float *p = (float *)malloc(sizeof(float) * shape_idx::prod_v<result_shape>);
        result_type r(p);
        alg::Accumulate<1, std::plus>(t234, r);
        std::cout << "----accumulate along axis , heap Tensor, no return----" << std::endl;
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(get<i>(r) == sum234_axis1[i]);
            }
        );
        delete p;
    }

    // any
    {
        std::cout << "----any----" << std::endl;
        auto any = alg::any(bmask);
        assert(any==true);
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
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(get<i>(any) == any234_axis1[i]);
            }
        );
    }
}