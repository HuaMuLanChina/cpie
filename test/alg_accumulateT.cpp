#include <cassert>
#include "alg_accumulateT.hpp"

#include "mpl/tensor.hpp"
#include "mpl/alg.hpp"
#include "mpl/functional.hpp"
#include "malloc.h"
#include "mpl/utls/for_range_i.hpp"
#include "mpl/utls/for_shape_i.hpp"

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
    static const float sum234_axis0[12] = {100, 102, 104, 106, 120, 122, 124, 126, 140, 142, 144, 146};
    static const float sum234_axis1[8] = {30, 33, 36, 39, 330, 333, 336, 339};
    static const float sum234_axis2[6] = {6, 46, 86, 406, 446, 486};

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
    static const float sum_inplace_bmask[24] = {0, 1, 2, 3, 10, 11, 12, 13, 30, 21, 22, 23, 130, 101, 102, 103, 240, 111, 112, 113, 360, 121, 122, 123};
    static const float sum234_axis0_inplace_bmask[24] = {0, 1, 2, 3, 10, 11, 12, 13, 20, 21, 22, 23, 100, 101, 102, 103, 120, 111, 112, 113, 140, 121, 122, 123};
    static const float sum234_axis1_inplace_bmask[24] = {0, 1, 2, 3, 10, 11, 12, 13, 30, 21, 22, 23, 100, 101, 102, 103, 210, 111, 112, 113, 330, 121, 122, 123};
    static const float bmsum = 360;

    /* python:
    aa = aa.reshape(2,3,4)
    bmask = np.array([True,False,False,False])
    np.sum(aa,axis=1,where=bmask).flatten()
    #array([ 30,   0,   0,   0, 330,   0,   0,   0])
    */
    static const float sum234_axis0_mask4[12] = {100, 0, 0, 0, 120, 0, 0, 0, 140, 0, 0, 0};
    static const float sum234_axis1_mask4[8] = {30, 0, 0, 0, 330, 0, 0, 0};
    static const float sum234_axis2_mask4[6] = {0, 10, 20, 100, 110, 120};

    /* python:
    Booleans = (row_mask>0).reshape(2,3,4)
    aa = aa.reshape(2,3,4)
    np.sum(aa,axis=1,where=Booleans).flatten()
    #array([ 20,  33,  14,  26,   0, 333,   0, 339])
    */
    static const float sum234_axis0_mask24[12] = {0, 102, 2, 106, 0, 122, 12, 113, 20, 142, 0, 146};
    static const float sum234_axis1_mask24[8] = {20, 33, 14, 26, 0, 333, 0, 339};
    static const float sum234_axis2_mask24[6] = {6, 23, 64, 204, 224, 244};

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
    static const float sum24_axis0_mask324[4] = {0, 4, 6, 4};
    static const float sum24_axis0_inplace_mask324[8] = {1, 2, 3, 4, 1, 4, 6, 4};
    static const float sum24_axis1_inplace_mask324[8] = {1, 2, 5, 9, 1, 2, 5, 4};
    static const float sum24_axis1_mask324[2] = {9, 5};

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

    static const float zero_inital = 0;
    static const float zero_inital2[2] = {0, 0};
    static const float zero_inital3[3] = {0, 0, 0};
    static const float zero_inital4[4] = {0, 0, 0, 0};
    static const float zero_inital24[2][4] = {0, 0, 0, 0, 0, 0, 0, 0};

    using T2134 = tensor<float, shape_idx::shape<2, 1, 3, 4>>;
    using T234 = tensor<float, shape_idx::shape<2, 3, 4>>;
    using T324 = tensor<float, shape_idx::shape<3, 2, 4>>;
    using T24 = tensor<float, shape_idx::shape<2, 4>>;
    using T1 = tensor<float, shape_idx::shape<24>>;
} // namespace accumulateT_test_data

void test_accumulate()
{
    using namespace accumulateT_test_data;

    std::cout << "}-----test_accumulate-----{" << std::endl;

    {
        T2134 t2134(row_major);
        auto sum = alg::accumulate<std::plus>(t2134);
        assert(sum == 1476);
    }

    {
        T2134 t2134(row_major);
        auto sum = alg::accumulate<std::plus>(t2134, zero_inital);
        assert(sum == 1476);
    }

    {
        T2134 t2134(row_major);
        auto x = alg::accumulate_inplace<std::plus>(t2134);
        assert(_get<23>(t2134) == 1476);
        assert(x == 1476);
    }

    {
        T2134 t2134(row_major);
        auto x = alg::accumulate_inplace<std::plus>(t2134, zero_inital);
        assert(_get<23>(t2134) == 1476);
        assert(x == 1476);
    }

    {
        T2134 t2134(row_major);
        T2134 m2134(row_mask);
        auto f = [](auto i)
        {
            return i > 0;
        };
        auto m = x_unary(m2134, f);
        auto sum = alg::accumulate_m<std::plus>(t2134, m);
        std::cout << "----accumulate with mask----" << std::endl;
        assert(sum == msum);
    }

    {
        T2134 t2134(row_major);
        T2134 m2134(row_mask);
        auto f = [](auto i)
        {
            return i > 0;
        };
        auto m = x_unary(m2134, f);
        auto sum = alg::accumulate_m<std::plus>(t2134, m, zero_inital);
        std::cout << "----accumulate with mask zero_inital----" << std::endl;
        assert(sum == msum);
    }

    {
        T2134 t2134(row_major);
        auto sum = alg::accumulate_m<std::plus>(t2134, bmask);
        std::cout << "----accumulate with mask brodcasting ----" << std::endl;
        assert(sum == bmsum);
    }

    {
        T2134 t2134(row_major);
        auto sum = alg::accumulate_m<std::plus>(t2134, bmask, zero_inital);
        std::cout << "----accumulate with mask brodcasting zero_inital----" << std::endl;
        assert(sum == bmsum);
    }

    {
        std::cout << "----accumulate_m_inplace ,mask brodcasting ----" << std::endl;
        T2134 t2134(row_major);
        alg::accumulate_m_inplace<std::plus>(t2134, bmask);
        utls::for_range_i<24>(
            [&](auto i)
            {
                assert(_get<i>(t2134) == sum_inplace_bmask[i]);
            });
    }

    {
        std::cout << "----accumulate_m_inplace ,mask brodcasting zero_inital ----" << std::endl;
        T2134 t2134(row_major);
        alg::accumulate_m_inplace<std::plus>(t2134, bmask, zero_inital);
        utls::for_range_i<24>(
            [&](auto i)
            {
                assert(_get<i>(t2134) == sum_inplace_bmask[i]);
            });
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

    {
        T1 t1(row_major);
        auto sum = alg::accumulate<0, std::plus>(t1);
        assert(_get<0>(sum) == 1476);
    }

    {
        T1 t1(row_major);
        auto sum = alg::accumulate<0, std::plus>(t1, zero_inital);
        assert(_get<0>(sum) == 1476);
    }

    {
        T1 t1(row_major);
        float x[1];
        alg::Accumulate<0, std::plus>(t1, x);
        assert(_get<0>(x) == 1476);
    }

    {
        T1 t1(row_major);
        float x[1];
        alg::Accumulate<0, std::plus>(t1, x, zero_inital);
        assert(_get<0>(x) == 1476);
    }

    {
        T1 t1(row_major);
        T1 tm1(row_mask);
        auto f = [](auto i)
        { return i > 0; };
        auto bm = x_unary(tm1, f);
        auto sum = alg::accumulate_m<0, std::plus>(t1, bm);
        assert(_get<0>(sum) == 765);
    }

    {
        T1 t1(row_major);
        T1 tm1(row_mask);
        auto f = [](auto i)
        { return i > 0; };
        auto bm = x_unary(tm1, f);
        auto sum = alg::accumulate_m<0, std::plus>(t1, bm, zero_inital);
        assert(_get<0>(sum) == 765);
    }

    {
        T1 t1(row_major);
        T1 tm1(row_mask);
        float x[1];
        auto f = [](auto i)
        { return i > 0; };
        auto bm = x_unary(tm1, f);
        alg::Accumulate_m<0, std::plus>(t1, x, bm);
        assert(_get<0>(x) == 765);
    }

    {
        T1 t1(row_major);
        T1 tm1(row_mask);
        float x[1];
        auto f = [](auto i)
        { return i > 0; };
        auto bm = x_unary(tm1, f);
        alg::Accumulate_m<0, std::plus>(t1, x, bm, zero_inital);
        assert(_get<0>(x) == 765);
    }

    // accumulate along axis
    {
        T234 t234(row_major);
        auto sum = alg::accumulate<0, std::plus>(t234);
        std::cout << "----accumulate (2,3,4) axis 0----" << std::endl;
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(_get<i>(sum) == sum234_axis0[i]);
            });
    }

    // accumulate along axis
    {
        T234 t234(row_major);
        auto sum = alg::accumulate<0, std::plus>(t234, zero_inital4);
        std::cout << "----accumulate (2,3,4) axis 0 ,zero_inital4----" << std::endl;
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(_get<i>(sum) == sum234_axis0[i]);
            });
    }

    // accumulate along axis
    {
        T234 t234(row_major);
        auto sum = alg::accumulate<1, std::plus>(t234);
        std::cout << "----accumulate (2,3,4) axis 1----" << std::endl;
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(_get<i>(sum) == sum234_axis1[i]);
            });
    }

    {
        T234 t234(row_major);
        auto sum = alg::accumulate<1, std::plus>(t234, zero_inital4);
        std::cout << "----accumulate (2,3,4) axis 1 zero_inital4----" << std::endl;
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(_get<i>(sum) == sum234_axis1[i]);
            });
    }

    {
        T234 t234(row_major);
        auto sum = alg::accumulate<2, std::plus>(t234);
        std::cout << "----accumulate (2,3,4) axis 2----" << std::endl;
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(sum) == sum234_axis2[i]);
            });
    }

    {
        T234 t234(row_major);
        auto sum = alg::accumulate<2, std::plus>(t234, zero_inital3);
        std::cout << "----accumulate (2,3,4) axis 2 zero_inital3----" << std::endl;
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(sum) == sum234_axis2[i]);
            });
    }

    {
        T234 t234(row_major);
        alg::accumulate_inplace<0, std::plus>(t234);
        std::cout << "----accumulate_inplace (2,3,4) axis 0----" << std::endl;
        utls::for_shape_i<shape_idx::shape<3, 4>>(
            [&](auto i, auto j)
            {
                using sel = shape_idx::select<1, i, j>;
                assert((_get<sel>(t234) == sum234_axis0[shape_idx::map_indices_2_linear_v<shape_idx::shape<3, 4>, i, j>]));
            });
    }

    {
        std::cout << "----accumulate_inplace (2,3,4) axis 0 zero_inital4----" << std::endl;
        T234 t234(row_major);
        alg::accumulate_inplace<0, std::plus>(t234, zero_inital4);
        utls::for_shape_i<shape_idx::shape<3, 4>>(
            [&](auto i, auto j)
            {
                using sel = shape_idx::select<1, i, j>;
                assert((_get<sel>(t234) == sum234_axis0[shape_idx::map_indices_2_linear_v<shape_idx::shape<3, 4>, i, j>]));
            });
    }

    // accumulate_inplace along axis
    {
        T234 t234(row_major);
        alg::accumulate_inplace<1, std::plus>(t234);
        std::cout << "----accumulate_inplace (2,3,4) axis 1----" << std::endl;
        utls::for_shape_i<shape_idx::shape<2, 4>>(
            [&](auto i, auto j)
            {
                using sel = shape_idx::select<i, 2, j>;
                assert((_get<sel>(t234) == sum234_axis1[shape_idx::map_indices_2_linear_v<shape_idx::shape<2, 4>, i, j>]));
            });
    }

    {
        T234 t234(row_major);
        alg::accumulate_inplace<1, std::plus>(t234, zero_inital4);
        std::cout << "----accumulate_inplace (2,3,4) axis 1 zero_inital4----" << std::endl;
        utls::for_shape_i<shape_idx::shape<2, 4>>(
            [&](auto i, auto j)
            {
                using sel = shape_idx::select<i, 2, j>;
                assert((_get<sel>(t234) == sum234_axis1[shape_idx::map_indices_2_linear_v<shape_idx::shape<2, 4>, i, j>]));
            });
    }

    {
        T234 t234(row_major);
        alg::accumulate_inplace<2, std::plus>(t234);
        std::cout << "----accumulate_inplace (2,3,4) axis 2----" << std::endl;
        utls::for_shape_i<shape_idx::shape<2, 3>>(
            [&](auto i, auto j)
            {
                using sel = shape_idx::select<i, j, 3>;
                assert((_get<sel>(t234) == sum234_axis2[shape_idx::map_indices_2_linear_v<shape_idx::shape<2, 3>, i, j>]));
            });
    }

    {
        T234 t234(row_major);
        alg::accumulate_inplace<2, std::plus>(t234, zero_inital3);
        std::cout << "----accumulate_inplace (2,3,4) axis 2 zero_inital3----" << std::endl;
        utls::for_shape_i<shape_idx::shape<2, 3>>(
            [&](auto i, auto j)
            {
                using sel = shape_idx::select<i, j, 3>;
                assert((_get<sel>(t234) == sum234_axis2[shape_idx::map_indices_2_linear_v<shape_idx::shape<2, 3>, i, j>]));
            });
    }

    // accumulate along axis keepdims
    {
        std::cout << "----accumulate (2,3,4) axis 0 keepdims----" << std::endl;
        T234 t234(row_major);
        auto sum = alg::accumulate<0, std::plus, true>(t234);
        static_assert(std::is_same_v<dimension_t<decltype(sum)>, shape_idx::shape<1, 3, 4>>);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(_get<i>(sum) == sum234_axis0[i]);
            });
    }

    {
        std::cout << "----accumulate (2,3,4) axis 0 keepdims zero_inital4----" << std::endl;
        T234 t234(row_major);
        auto sum = alg::accumulate<0, std::plus, true>(t234, zero_inital4);
        static_assert(std::is_same_v<dimension_t<decltype(sum)>, shape_idx::shape<1, 3, 4>>);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(_get<i>(sum) == sum234_axis0[i]);
            });
    }

    {
        std::cout << "----accumulate (2,3,4) axis 1 keepdims----" << std::endl;
        T234 t234(row_major);
        auto sum = alg::accumulate<1, std::plus, true>(t234);
        static_assert(std::is_same_v<dimension_t<decltype(sum)>, shape_idx::shape<2, 1, 4>>);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(_get<i>(sum) == sum234_axis1[i]);
            });
    }

    {
        std::cout << "----accumulate (2,3,4) axis 1 keepdims zero_inital4----" << std::endl;
        T234 t234(row_major);
        auto sum = alg::accumulate<1, std::plus, true>(t234, zero_inital4);
        static_assert(std::is_same_v<dimension_t<decltype(sum)>, shape_idx::shape<2, 1, 4>>);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(_get<i>(sum) == sum234_axis1[i]);
            });
    }

    {
        std::cout << "----accumulate (2,3,4) axis 2 keepdims----" << std::endl;
        T234 t234(row_major);
        auto sum = alg::accumulate<2, std::plus, true>(t234);
        static_assert(std::is_same_v<dimension_t<decltype(sum)>, shape_idx::shape<2, 3, 1>>);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(sum) == sum234_axis2[i]);
            });
    }

    {
        std::cout << "----accumulate (2,3,4) axis 2 keepdims zero_inital----" << std::endl;
        T234 t234(row_major);
        auto sum = alg::accumulate<2, std::plus, true>(t234, zero_inital);
        static_assert(std::is_same_v<dimension_t<decltype(sum)>, shape_idx::shape<2, 3, 1>>);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(sum) == sum234_axis2[i]);
            });
    }

    // accumulate along axis using mask
    {
        std::cout << "----accumulate (2,3,4) axis 0 mask----" << std::endl;
        T234 t234(row_major);
        auto sum = alg::accumulate_m<0, std::plus>(t234, bmask);
        utls::for_range_i<12>(
            [&](auto i)
            {
                assert(_get<i>(sum) == sum234_axis0_mask4[i]);
            });
    }

    {
        std::cout << "----accumulate (2,3,4) axis 0 mask zero_inital4----" << std::endl;
        T234 t234(row_major);
        auto sum = alg::accumulate_m<0, std::plus>(t234, bmask, zero_inital4);
        utls::for_range_i<12>(
            [&](auto i)
            {
                assert(_get<i>(sum) == sum234_axis0_mask4[i]);
            });
    }

    {
        std::cout << "----accumulate (2,3,4) axis 1 mask----" << std::endl;
        T234 t234(row_major);
        auto sum = alg::accumulate_m<1, std::plus>(t234, bmask);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(_get<i>(sum) == sum234_axis1_mask4[i]);
            });
    }

    {
        std::cout << "----accumulate (2,3,4) axis 1 mask zero_inital4----" << std::endl;
        T234 t234(row_major);
        auto sum = alg::accumulate_m<1, std::plus>(t234, bmask, zero_inital4);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(_get<i>(sum) == sum234_axis1_mask4[i]);
            });
    }

    {
        std::cout << "----accumulate (2,3,4) axis 2 using mask----" << std::endl;
        T234 t234(row_major);
        auto sum = alg::accumulate_m<2, std::plus>(t234, bmask);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(sum) == sum234_axis2_mask4[i]);
            });
    }

    {
        std::cout << "----accumulate (2,3,4) axis 2 using mask zero_inital3----" << std::endl;
        T234 t234(row_major);
        auto sum = alg::accumulate_m<2, std::plus>(t234, bmask, zero_inital3);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(sum) == sum234_axis2_mask4[i]);
            });
    }

    {
        std::cout << "----accumulate_m_inplace (2,3,4),axis 0,mask----" << std::endl;
        T234 t234(row_major);
        auto sum = alg::accumulate_m_inplace<0, std::plus>(t234, bmask);
        utls::for_range_i<24>(
            [&](auto i)
            {
                assert(_get<i>(t234) == sum234_axis0_inplace_bmask[i]);
            });
        utls::for_range_i<12>(
            [&](auto i)
            {
                assert(_get<i>(sum) == sum234_axis0_mask4[i]);
            });
    }

    {
        std::cout << "----accumulate_m_inplace (2,3,4),axis 0,mask ,zero_inital4----" << std::endl;
        T234 t234(row_major);
        auto sum = alg::accumulate_m_inplace<0, std::plus>(t234, bmask, zero_inital4);
        utls::for_range_i<24>(
            [&](auto i)
            {
                assert(_get<i>(t234) == sum234_axis0_inplace_bmask[i]);
            });
        utls::for_range_i<12>(
            [&](auto i)
            {
                assert(_get<i>(sum) == sum234_axis0_mask4[i]);
            });
    }

    {
        std::cout << "----accumulate_m_inplace(2,3,4),axis 1,mask----" << std::endl;
        T234 t234(row_major);
        auto sum = alg::accumulate_m_inplace<1, std::plus>(t234, bmask);
        utls::for_range_i<24>(
            [&](auto i)
            {
                assert(_get<i>(t234) == sum234_axis1_inplace_bmask[i]);
            });
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(_get<i>(sum) == sum234_axis1_mask4[i]);
            });
    }

    {
        std::cout << "----accumulate_m_inplace(2,3,4),axis 1,mask,zero_inital4----" << std::endl;
        T234 t234(row_major);
        auto sum = alg::accumulate_m_inplace<1, std::plus>(t234, bmask, zero_inital4);
        utls::for_range_i<24>(
            [&](auto i)
            {
                assert(_get<i>(t234) == sum234_axis1_inplace_bmask[i]);
            });
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(_get<i>(sum) == sum234_axis1_mask4[i]);
            });
    }

    {
        std::cout << "----accumulate_m_inplace(2,3,4),axis 2,mask----" << std::endl;
        T234 t234(row_major);
        auto sum = alg::accumulate_m_inplace<2, std::plus>(t234, bmask);
        utls::for_range_i<24>(
            [&](auto i)
            {
                assert(_get<i>(t234) == row_major[i]);
            });
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(sum) == sum234_axis2_mask4[i]);
            });
    }

    {
        std::cout << "----accumulate_m_inplace(2,3,4),axis 2,mask,zero_inital3----" << std::endl;
        T234 t234(row_major);
        auto sum = alg::accumulate_m_inplace<2, std::plus>(t234, bmask, zero_inital3);
        utls::for_range_i<24>(
            [&](auto i)
            {
                assert(_get<i>(t234) == row_major[i]);
            });
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(sum) == sum234_axis2_mask4[i]);
            });
    }

    // Accumulate along axis no return
    {
        std::cout << "----Accumulate along axis 0 no return----" << std::endl;
        const int axis = 0;
        T234 t234(row_major);
        using result_shape = alg::accumulate_result_shape_t<T234, axis>;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        alg::Accumulate<axis, std::plus>(t234, r);
        utls::for_range_i<12>(
            [&](auto i)
            {
                assert(_get<i>(r) == sum234_axis0[i]);
            });
    }

    {
        std::cout << "----Accumulate along axis 0 no return zero_inital4----" << std::endl;
        const int axis = 0;
        T234 t234(row_major);
        using result_shape = alg::accumulate_result_shape_t<T234, axis>;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        alg::Accumulate<axis, std::plus>(t234, r, zero_inital4);
        utls::for_range_i<12>(
            [&](auto i)
            {
                assert(_get<i>(r) == sum234_axis0[i]);
            });
    }

    {
        std::cout << "----Accumulate along axis 1 no return----" << std::endl;
        T234 t234(row_major);
        using result_shape = alg::accumulate_result_shape_t<T234, 1>;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        alg::Accumulate<1, std::plus>(t234, r);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(_get<i>(r) == sum234_axis1[i]);
            });
    }

    {
        std::cout << "----Accumulate along axis 1 no return zero_inital4----" << std::endl;
        T234 t234(row_major);
        using result_shape = alg::accumulate_result_shape_t<T234, 1>;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        alg::Accumulate<1, std::plus>(t234, r, zero_inital4);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(_get<i>(r) == sum234_axis1[i]);
            });
    }

    {
        std::cout << "----Accumulate along axis 2 no return----" << std::endl;
        const int axis = 2;
        T234 t234(row_major);
        using result_shape = alg::accumulate_result_shape_t<T234, axis>;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        alg::Accumulate<axis, std::plus>(t234, r);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(r) == sum234_axis2[i]);
            });
    }

    {
        std::cout << "----Accumulate along axis 2 no return zero_inital3----" << std::endl;
        const int axis = 2;
        T234 t234(row_major);
        using result_shape = alg::accumulate_result_shape_t<T234, axis>;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        alg::Accumulate<axis, std::plus>(t234, r, zero_inital3);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(r) == sum234_axis2[i]);
            });
    }

    // accumulate along axis no return
    {
        std::cout << "----Accumulate_inplace (2,3,4) axis 0 no return----" << std::endl;
        const int axis = 0;
        T234 t234(row_major);
        using result_shape = alg::accumulate_result_shape_t<T234, axis>;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        alg::Accumulate_inplace<axis, std::plus>(t234, r);
        utls::for_shape_i<shape_idx::shape<3, 4>>(
            [&](auto i, auto j)
            {
                using sel = shape_idx::select<1, i, j>;
                assert((_get<sel>(t234) == sum234_axis0[shape_idx::map_indices_2_linear_v<shape_idx::shape<3, 4>, i, j>]));
            });
        utls::for_range_i<12>(
            [&](auto i)
            {
                assert(_get<i>(r) == sum234_axis0[i]);
            });
    }

    {
        std::cout << "----Accumulate_inplace (2,3,4) axis 0 no return zero_inital4----" << std::endl;
        const int axis = 0;
        T234 t234(row_major);
        using result_shape = alg::accumulate_result_shape_t<T234, axis>;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        alg::Accumulate_inplace<axis, std::plus>(t234, r, zero_inital4);
        utls::for_shape_i<shape_idx::shape<3, 4>>(
            [&](auto i, auto j)
            {
                using sel = shape_idx::select<1, i, j>;
                assert((_get<sel>(t234) == sum234_axis0[shape_idx::map_indices_2_linear_v<shape_idx::shape<3, 4>, i, j>]));
            });
        utls::for_range_i<12>(
            [&](auto i)
            {
                assert(_get<i>(r) == sum234_axis0[i]);
            });
    }

    {
        std::cout << "----Accumulate_inplace along axis no return----" << std::endl;
        T234 t234(row_major);
        using result_shape = alg::accumulate_result_shape_t<T234, 1>;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        alg::Accumulate_inplace<1, std::plus>(t234, r);
        utls::for_shape_i<shape_idx::shape<2, 4>>(
            [&](auto i, auto j)
            {
                using sel = shape_idx::select<i, 2, j>;
                assert((_get<sel>(t234) == sum234_axis1[shape_idx::map_indices_2_linear_v<shape_idx::shape<2, 4>, i, j>]));
            });
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(_get<i>(r) == sum234_axis1[i]);
            });
    }

    {
        std::cout << "----Accumulate_inplace along axis no return zero_inital4----" << std::endl;
        T234 t234(row_major);
        using result_shape = alg::accumulate_result_shape_t<T234, 1>;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        alg::Accumulate_inplace<1, std::plus>(t234, r, zero_inital4);
        utls::for_shape_i<shape_idx::shape<2, 4>>(
            [&](auto i, auto j)
            {
                using sel = shape_idx::select<i, 2, j>;
                assert((_get<sel>(t234) == sum234_axis1[shape_idx::map_indices_2_linear_v<shape_idx::shape<2, 4>, i, j>]));
            });
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(_get<i>(r) == sum234_axis1[i]);
            });
    }

    {
        std::cout << "----Accumulate_inplace (2,3,4) axis 0 no return----" << std::endl;
        const int axis = 2;
        T234 t234(row_major);
        using result_shape = alg::accumulate_result_shape_t<T234, axis>;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        alg::Accumulate_inplace<axis, std::plus>(t234, r);
        utls::for_shape_i<shape_idx::shape<2, 3>>(
            [&](auto i, auto j)
            {
                using sel = shape_idx::select<i, j, 3>;
                assert((_get<sel>(t234) == sum234_axis2[shape_idx::map_indices_2_linear_v<shape_idx::shape<2, 3>, i, j>]));
            });
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(r) == sum234_axis2[i]);
            });
    }

    {
        std::cout << "----Accumulate_inplace (2,3,4) axis 0 no return,zero_inital3----" << std::endl;
        const int axis = 2;
        T234 t234(row_major);
        using result_shape = alg::accumulate_result_shape_t<T234, axis>;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        alg::Accumulate_inplace<axis, std::plus>(t234, r, zero_inital3);
        utls::for_shape_i<shape_idx::shape<2, 3>>(
            [&](auto i, auto j)
            {
                using sel = shape_idx::select<i, j, 3>;
                assert((_get<sel>(t234) == sum234_axis2[shape_idx::map_indices_2_linear_v<shape_idx::shape<2, 3>, i, j>]));
            });
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(r) == sum234_axis2[i]);
            });
    }

    // accumulate along axis no return
    {
        std::cout << "----Accumulate along axis 0, no return, keepdims----" << std::endl;
        const int axis = 0;
        T234 t234(row_major);
        using result_shape = alg::accumulate_result_shape_t<T234, axis, true>;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        alg::Accumulate<axis, std::plus, true>(t234, r);
        static_assert(std::is_same_v<dimension_t<decltype(r)>, shape_idx::shape<1, 3, 4>>);
        utls::for_range_i<12>(
            [&](auto i)
            {
                assert(_get<i>(r) == sum234_axis0[i]);
            });
    }

    {
        std::cout << "----Accumulate along axis 0, no return, keepdims,zero_inital4----" << std::endl;
        const int axis = 0;
        T234 t234(row_major);
        using result_shape = alg::accumulate_result_shape_t<T234, axis, true>;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        alg::Accumulate<axis, std::plus, true>(t234, r, zero_inital4);
        static_assert(std::is_same_v<dimension_t<decltype(r)>, shape_idx::shape<1, 3, 4>>);
        utls::for_range_i<12>(
            [&](auto i)
            {
                assert(_get<i>(r) == sum234_axis0[i]);
            });
    }

    {
        std::cout << "----Accumulate along axis 1, no return, keepdims----" << std::endl;
        T234 t234(row_major);
        using result_shape = alg::accumulate_result_shape_t<T234, 1, true>;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        alg::Accumulate<1, std::plus, true>(t234, r);
        static_assert(std::is_same_v<dimension_t<decltype(r)>, shape_idx::shape<2, 1, 4>>);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(_get<i>(r) == sum234_axis1[i]);
            });
    }

    {
        std::cout << "----Accumulate along axis 1, no return, keepdims,zero_inital4----" << std::endl;
        T234 t234(row_major);
        using result_shape = alg::accumulate_result_shape_t<T234, 1, true>;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        alg::Accumulate<1, std::plus, true>(t234, r, zero_inital4);
        static_assert(std::is_same_v<dimension_t<decltype(r)>, shape_idx::shape<2, 1, 4>>);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(_get<i>(r) == sum234_axis1[i]);
            });
    }

    {
        std::cout << "----Accumulate along axis 2, no return, keepdims----" << std::endl;
        const int axis = 2;
        T234 t234(row_major);
        using result_shape = alg::accumulate_result_shape_t<T234, axis, true>;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        alg::Accumulate<axis, std::plus, true>(t234, r);
        static_assert(std::is_same_v<dimension_t<decltype(r)>, shape_idx::shape<2, 3, 1>>);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(r) == sum234_axis2[i]);
            });
    }

    {
        std::cout << "----Accumulate along axis 2, no return, keepdims,zero_inital----" << std::endl;
        const int axis = 2;
        T234 t234(row_major);
        using result_shape = alg::accumulate_result_shape_t<T234, axis, true>;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        alg::Accumulate<axis, std::plus, true>(t234, r, zero_inital);
        static_assert(std::is_same_v<dimension_t<decltype(r)>, shape_idx::shape<2, 3, 1>>);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(r) == sum234_axis2[i]);
            });
    }

    // accumulate along axis using mask no return
    {
        std::cout << "----Accumulate_m (2,3,4) 0 , mask24 , no return----" << std::endl;
        const int axis = 0;
        T234 t234(row_major);
        T234 m234(row_mask);
        auto f = [](auto i)
        {
            return i > 0;
        };
        auto m = x_unary(m234, f);
        using result_shape = alg::accumulate_result_shape_t<T234, axis>;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        alg::Accumulate_m<axis, std::plus>(t234, r, m);
        utls::for_range_i<12>(
            [&](auto i)
            {
                assert(_get<i>(r) == sum234_axis0_mask24[i]);
            });
    }

    {
        std::cout << "----Accumulate_m (2,3,4) 0 , mask24 , no return,zero_inital4----" << std::endl;
        const int axis = 0;
        T234 t234(row_major);
        T234 m234(row_mask);
        auto f = [](auto i)
        {
            return i > 0;
        };
        auto m = x_unary(m234, f);
        using result_shape = alg::accumulate_result_shape_t<T234, axis>;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        alg::Accumulate_m<axis, std::plus>(t234, r, m, zero_inital4);
        utls::for_range_i<12>(
            [&](auto i)
            {
                assert(_get<i>(r) == sum234_axis0_mask24[i]);
            });
    }

    {
        std::cout << "----Accumulate_m (2,3,4) axis 1, mask , no return----" << std::endl;
        T234 t234(row_major);
        T234 m234(row_mask);
        auto f = [](auto i)
        {
            return i > 0;
        };
        // views::transformation<T234, decltype(f)> m(m234);
        auto m = x_unary(m234, f);
        using result_shape = alg::accumulate_result_shape_t<T234, 1>;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        alg::Accumulate_m<1, std::plus>(t234, r, m);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(_get<i>(r) == sum234_axis1_mask24[i]);
            });
    }

    {
        std::cout << "----Accumulate_m (2,3,4) axis 1, mask , no return,zero_inital4----" << std::endl;
        T234 t234(row_major);
        T234 m234(row_mask);
        auto f = [](auto i)
        {
            return i > 0;
        };
        // views::transformation<T234, decltype(f)> m(m234);
        auto m = x_unary(m234, f);
        using result_shape = alg::accumulate_result_shape_t<T234, 1>;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        alg::Accumulate_m<1, std::plus>(t234, r, m, zero_inital4);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(_get<i>(r) == sum234_axis1_mask24[i]);
            });
    }

    {
        std::cout << "----Accumulate_m (2,3,4) axis 2 , mask24 , no return----" << std::endl;
        const int axis = 2;
        T234 t234(row_major);
        T234 m234(row_mask);
        auto f = [](auto i)
        {
            return i > 0;
        };
        auto m = x_unary(m234, f);
        using result_shape = alg::accumulate_result_shape_t<T234, axis>;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        alg::Accumulate_m<axis, std::plus>(t234, r, m);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(r) == sum234_axis2_mask24[i]);
            });
    }

    {
        std::cout << "----Accumulate_m (2,3,4) axis 2 , mask24 , no return----" << std::endl;
        const int axis = 2;
        T234 t234(row_major);
        T234 m234(row_mask);
        auto f = [](auto i)
        {
            return i > 0;
        };
        auto m = x_unary(m234, f);
        using result_shape = alg::accumulate_result_shape_t<T234, axis>;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        alg::Accumulate_m<axis, std::plus>(t234, r, m, zero_inital3);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(r) == sum234_axis2_mask24[i]);
            });
    }

    // accumulate along axis using mask no return
    {
        std::cout << "----Accumulate_m (2,4) axis , big mask ,no return----" << std::endl;
        const int axis = 0;
        T24 t24({1, 2, 3, 4, 1, 2, 3, 4});
        T324 m324(row_mask);
        auto f = [](auto i)
        {
            return i > 0;
        };
        auto m = x_unary(m324, f);
        using result_shape = alg::accumulate_result_shape_t<T24, axis>;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        alg::Accumulate_m<axis, std::plus>(t24, r, m);
        static_assert(std::is_same_v<result_shape, shape_idx::shape<4>>);
        utls::for_range_i<4>(
            [&](auto i)
            {
                assert(_get<i>(r) == sum24_axis0_mask324[i]);
            });
    }

    {
        std::cout << "----Accumulate_m (2,4) axis , big mask ,no return,zero_inital4----" << std::endl;
        const int axis = 0;
        T24 t24({1, 2, 3, 4, 1, 2, 3, 4});
        T324 m324(row_mask);
        auto f = [](auto i)
        {
            return i > 0;
        };
        auto m = x_unary(m324, f);
        using result_shape = alg::accumulate_result_shape_t<T24, axis>;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        alg::Accumulate_m<axis, std::plus>(t24, r, m, zero_inital4);
        static_assert(std::is_same_v<result_shape, shape_idx::shape<4>>);
        utls::for_range_i<4>(
            [&](auto i)
            {
                assert(_get<i>(r) == sum24_axis0_mask324[i]);
            });
    }

    // accumulate along axis using mask no return keep
    {
        std::cout << "----Accumulate_m (2,4) axis 0, big mask ,no return, keepdims----" << std::endl;
        const int axis = 0;
        T24 t24({1, 2, 3, 4, 1, 2, 3, 4});
        T324 m324(row_mask);
        auto f = [](auto i)
        {
            return i > 0;
        };
        auto m = x_unary(m324, f);
        using result_shape = alg::accumulate_result_shape_t<T24, axis, true>;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        alg::Accumulate_m<axis, std::plus, true>(t24, r, m);
        static_assert(std::is_same_v<result_shape, shape_idx::shape<1, 4>>);
        utls::for_range_i<4>(
            [&](auto i)
            {
                assert(_get<i>(r) == sum24_axis0_mask324[i]);
            });
    }

    {
        std::cout << "----Accumulate_m (2,4) axis 0, big mask ,no return, keepdims,zero_inital4----" << std::endl;
        const int axis = 0;
        T24 t24({1, 2, 3, 4, 1, 2, 3, 4});
        T324 m324(row_mask);
        auto f = [](auto i)
        {
            return i > 0;
        };
        auto m = x_unary(m324, f);
        using result_shape = alg::accumulate_result_shape_t<T24, axis, true>;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        alg::Accumulate_m<axis, std::plus, true>(t24, r, m, zero_inital4);
        static_assert(std::is_same_v<result_shape, shape_idx::shape<1, 4>>);
        utls::for_range_i<4>(
            [&](auto i)
            {
                assert(_get<i>(r) == sum24_axis0_mask324[i]);
            });
    }

    {
        std::cout << "----Accumulate_m (2,4) axis 1, big mask ,no return, keepdims----" << std::endl;
        T24 t24({1, 2, 3, 4, 1, 2, 3, 4});
        T324 m324(row_mask);
        auto f = [](auto i)
        {
            return i > 0;
        };
        auto m = x_unary(m324, f);
        using result_shape = alg::accumulate_result_shape_t<T24, 1, true>;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        alg::Accumulate_m<1, std::plus, true>(t24, r, m);
        static_assert(std::is_same_v<result_shape, shape_idx::shape<2, 1>>);
        utls::for_range_i<2>(
            [&](auto i)
            {
                assert(_get<i>(r) == sum24_axis1_mask324[i]);
            });
    }

    {
        std::cout << "----Accumulate_m (2,4) axis 1, big mask ,no return, keepdims,zero_inital----" << std::endl;
        T24 t24({1, 2, 3, 4, 1, 2, 3, 4});
        T324 m324(row_mask);
        auto f = [](auto i)
        {
            return i > 0;
        };
        auto m = x_unary(m324, f);
        using result_shape = alg::accumulate_result_shape_t<T24, 1, true>;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        alg::Accumulate_m<1, std::plus, true>(t24, r, m, zero_inital);
        static_assert(std::is_same_v<result_shape, shape_idx::shape<2, 1>>);
        utls::for_range_i<2>(
            [&](auto i)
            {
                assert(_get<i>(r) == sum24_axis1_mask324[i]);
            });
    }

    {
        std::cout << "----Accumulate_m_inplace (2,4) axis 0, big mask ,no return, keepdims----" << std::endl;
        const int axis = 0;
        T24 t24({1, 2, 3, 4, 1, 2, 3, 4});
        T324 m324(row_mask);
        auto f = [](auto i)
        {
            return i > 0;
        };
        /*
        x_unary:(3,2,4)b
        [[[false,true ,true ,true ]
        ++[false,true ,true ,false]]
        +[[true ,true ,false,true ]
        ++[false,true ,false,true ]]
        +[[false,true ,false,true ]
        ++[false,true ,false,true ]]]
        */
        auto m = x_unary(m324, f);
        using result_shape = alg::accumulate_result_shape_t<T24, axis, true>;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        alg::Accumulate_m_inplace<axis, std::plus, true>(t24, r, m);
        static_assert(std::is_same_v<result_shape, shape_idx::shape<1, 4>>);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert((_get<i>(t24) == sum24_axis0_inplace_mask324[i]));
            });
        utls::for_range_i<4>(
            [&](auto i)
            {
                assert(_get<i>(r) == sum24_axis0_mask324[i]);
            });
    }

    {
        std::cout << "----Accumulate_m_inplace (2,4) axis 0, big mask ,no return, keepdims,zero_inital4----" << std::endl;
        const int axis = 0;
        T24 t24({1, 2, 3, 4, 1, 2, 3, 4});
        T324 m324(row_mask);
        auto f = [](auto i)
        {
            return i > 0;
        };
        /*
        x_unary:(3,2,4)b
        [[[false,true ,true ,true ]
        ++[false,true ,true ,false]]
        +[[true ,true ,false,true ]
        ++[false,true ,false,true ]]
        +[[false,true ,false,true ]
        ++[false,true ,false,true ]]]
        */
        auto m = x_unary(m324, f);
        using result_shape = alg::accumulate_result_shape_t<T24, axis, true>;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        alg::Accumulate_m_inplace<axis, std::plus, true>(t24, r, m, zero_inital4);
        static_assert(std::is_same_v<result_shape, shape_idx::shape<1, 4>>);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert((_get<i>(t24) == sum24_axis0_inplace_mask324[i]));
            });
        utls::for_range_i<4>(
            [&](auto i)
            {
                assert(_get<i>(r) == sum24_axis0_mask324[i]);
            });
    }

    {
        std::cout << "----Accumulate_m_inplace (2,4) axis 1, big mask ,no return, keepdims----" << std::endl;
        T24 t24({1, 2, 3, 4, 1, 2, 3, 4});
        T324 m324(row_mask);
        auto f = [](auto i)
        {
            return i > 0;
        };
        /*
        x_unary:(3,2,4)b
        [[[false,true ,true ,true ]
        ++[false,true ,true ,false]]
        +[[true ,true ,false,true ]
        ++[false,true ,false,true ]]
        +[[false,true ,false,true ]
        ++[false,true ,false,true ]]]
        */
        auto m = x_unary(m324, f);
        using result_shape = alg::accumulate_result_shape_t<T24, 1, true>;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        alg::Accumulate_m_inplace<1, std::plus, true>(t24, r, m);
        static_assert(std::is_same_v<result_shape, shape_idx::shape<2, 1>>);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(_get<i>(t24) == sum24_axis1_inplace_mask324[i]);
            });
        utls::for_range_i<2>(
            [&](auto i)
            {
                assert(_get<i>(r) == sum24_axis1_mask324[i]);
            });
    }

    {
        std::cout << "----Accumulate_m_inplace (2,4) axis 1, big mask ,no return, keepdims,zero_inital----" << std::endl;
        T24 t24({1, 2, 3, 4, 1, 2, 3, 4});
        T324 m324(row_mask);
        auto f = [](auto i)
        {
            return i > 0;
        };
        /*
        x_unary:(3,2,4)b
        [[[false,true ,true ,true ]
        ++[false,true ,true ,false]]
        +[[true ,true ,false,true ]
        ++[false,true ,false,true ]]
        +[[false,true ,false,true ]
        ++[false,true ,false,true ]]]
        */
        auto m = x_unary(m324, f);
        using result_shape = alg::accumulate_result_shape_t<T24, 1, true>;
        using result_type = tensor<value_type_t<T234>, result_shape>;
        result_type r;
        alg::Accumulate_m_inplace<1, std::plus, true>(t24, r, m, zero_inital);
        static_assert(std::is_same_v<result_shape, shape_idx::shape<2, 1>>);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(_get<i>(t24) == sum24_axis1_inplace_mask324[i]);
            });
        utls::for_range_i<2>(
            [&](auto i)
            {
                assert(_get<i>(r) == sum24_axis1_mask324[i]);
            });
    }

    // accumulate along axis use heap Tensor no return
    {
        std::cout << "----Accumulate along axis 0, heap Tensor, no return----" << std::endl;
        const int axis = 0;
        T234 t234(row_major);
        using result_shape = alg::accumulate_result_shape_t<T234, axis>;
        using result_type = Tensor<value_type_t<T234>, result_shape>;
        float *p = (float *)malloc(sizeof(float) * shape_idx::prod_v<result_shape>);
        result_type r(p);
        alg::Accumulate<axis, std::plus>(t234, r);
        utls::for_range_i<12>(
            [&](auto i)
            {
                assert(_get<i>(r) == sum234_axis0[i]);
            });
        delete p;
    }

    {
        std::cout << "----Accumulate along axis 0, heap Tensor, no return,zero_inital4----" << std::endl;
        const int axis = 0;
        T234 t234(row_major);
        using result_shape = alg::accumulate_result_shape_t<T234, axis>;
        using result_type = Tensor<value_type_t<T234>, result_shape>;
        float *p = (float *)malloc(sizeof(float) * shape_idx::prod_v<result_shape>);
        result_type r(p);
        alg::Accumulate<axis, std::plus>(t234, r, zero_inital4);
        utls::for_range_i<12>(
            [&](auto i)
            {
                assert(_get<i>(r) == sum234_axis0[i]);
            });
        delete p;
    }

    {
        std::cout << "----Accumulate along axis 1, heap Tensor, no return----" << std::endl;
        T234 t234(row_major);
        using result_shape = alg::accumulate_result_shape_t<T234, 1>;
        using result_type = Tensor<value_type_t<T234>, result_shape>;
        float *p = (float *)malloc(sizeof(float) * shape_idx::prod_v<result_shape>);
        result_type r(p);
        alg::Accumulate<1, std::plus>(t234, r);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(_get<i>(r) == sum234_axis1[i]);
            });
        delete p;
    }

    {
        std::cout << "----Accumulate along axis 1, heap Tensor, no return,zero_inital4----" << std::endl;
        T234 t234(row_major);
        using result_shape = alg::accumulate_result_shape_t<T234, 1>;
        using result_type = Tensor<value_type_t<T234>, result_shape>;
        float *p = (float *)malloc(sizeof(float) * shape_idx::prod_v<result_shape>);
        result_type r(p);
        alg::Accumulate<1, std::plus>(t234, r, zero_inital4);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(_get<i>(r) == sum234_axis1[i]);
            });
        delete p;
    }

    {
        std::cout << "----Accumulate along axis 0, heap Tensor, no return----" << std::endl;
        const int axis = 2;
        T234 t234(row_major);
        using result_shape = alg::accumulate_result_shape_t<T234, axis>;
        using result_type = Tensor<value_type_t<T234>, result_shape>;
        float *p = (float *)malloc(sizeof(float) * shape_idx::prod_v<result_shape>);
        result_type r(p);
        alg::Accumulate<axis, std::plus>(t234, r);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(r) == sum234_axis2[i]);
            });
        delete p;
    }

    {
        std::cout << "----Accumulate along axis 0, heap Tensor, no return,zero_inital3----" << std::endl;
        const int axis = 2;
        T234 t234(row_major);
        using result_shape = alg::accumulate_result_shape_t<T234, axis>;
        using result_type = Tensor<value_type_t<T234>, result_shape>;
        float *p = (float *)malloc(sizeof(float) * shape_idx::prod_v<result_shape>);
        result_type r(p);
        alg::Accumulate<axis, std::plus>(t234, r, zero_inital3);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(_get<i>(r) == sum234_axis2[i]);
            });
        delete p;
    }
}