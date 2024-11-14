#include "view_concatenateT.hpp"
#include <cassert>
#include "mpl/tensor.hpp"
#include "mpl/utls/for_range_i.hpp"

using namespace cpie::mpl;

namespace concatenateT_test_data
{
    // static only-in-this-file data for testing

    static const int i0 = 0, i1 = 1, i2 = 2, i3 = 3, i4 = 4, i5 = 5;
    static const float da0[6] = {i0, i1, i2, i3, i4, i5};
    static const float da1[6] = {i0 * 2, i1 * 2, i2 * 2, i3 * 2, i4 * 2, i5 * 2};
    static const float add[6] = {i0 * 3, i1 * 3, i2 * 3, i3 * 3, i4 * 3, i5 * 3};

    /*
    a = np.arange(6)
    b = a*2
    aa = a.reshape(2,1,3)
    bb = b.reshape(2,1,3)
    cc = np.concat((aa,bb),axis=1)
    cc.flatten()
    #array([ 0,  1,  2,  0,  2,  4,  3,  4,  5,  6,  8, 10])
    */
    static const float concat213by213aixs1[12] = {0, 1, 2, 0, 2, 4, 3, 4, 5, 6, 8, 10};
    /*
    np.concat((aa,bb),axis=1).flatten()
    #array([ 0,  1,  2,  3,  4,  5,  0,  2,  4,  6,  8, 10])
    */
    static const float concat213by213aixs0[12] = {0, 1, 2, 3, 4, 5, 0, 2, 4, 6, 8, 10};
    /*
    np.concat((aa,bb),axis=2).flatten()
    #array([ 0,  1,  2,  0,  2,  4,  3,  4,  5,  6,  8, 10])
    */
    static const float concat213by213aixs2[12] = {0, 1, 2, 0, 2, 4, 3, 4, 5, 6, 8, 10};

    /*
    dd = np.concat((cc,aa),axis=1)
    dd.raval()
    #array([ 0,  1,  2,  0,  2,  4,  0,  1,  2,  3,  4,  5,  6,  8, 10,  3,  4,
        5])
    */
    static const float concat213by213by213aixs1[18] = {0, 1, 2, 0, 2, 4, 0, 1, 2, 3, 4, 5, 6, 8, 10, 3, 4, 5};

    using T213 = tensor<float, shape_idx::shape<2, 1, 3>>;
    using T233 = tensor<float, shape_idx::shape<2, 3, 3>>;

    static_assert(std::is_same_v<shape_idx::shape<2, 4, 3>, views::concatenate_result_shape_t<T213, T233, 1>>);
    static_assert(std::is_same_v<shape_idx::shape<2, 4, 3>, views::concatenate_result_shape_t<T213, T233, -2>>);
} // namespace concatenateT_test_data

void test_concatenate()
{
    using namespace concatenateT_test_data;

    {
        float t0[2][1][3] = {i0, i1, i2, i3, i4, i5};
        float t1[2][1][3] = {i0 * 2, i1 * 2, i2 * 2, i3 * 2, i4 * 2, i5 * 2};
        auto cv = x_concat<1>(t0, t1);
        auto mcv = x_concat<-2>(t0, t1);
        static_assert(std::is_same_v<dimension_t<decltype(cv)>, shape_idx::shape<2,2,3>>);
        static_assert(std::is_same_v<dimension_t<decltype(mcv)>, shape_idx::shape<2,2,3>>);
        utls::for_range_i<12>(
            [&](auto i)
            {
                assert(_get<i>(cv) == concat213by213aixs1[i]);
            });
    }

    {
        float t0[2][1][3] = {i0, i1, i2, i3, i4, i5};
        float t1[2][1][3] = {i0 * 2, i1 * 2, i2 * 2, i3 * 2, i4 * 2, i5 * 2};
        auto v = v_concat<1>(t0, t1);
        static_assert(std::is_same_v<dimension_t<decltype(v)>, shape_idx::shape<2,2,3>>);
        utls::for_range_i<12>(
            [&](auto i)
            {
                assert(_get<i>(v) == concat213by213aixs1[i]);
            });
    }

    {
        float t0[2][1][3] = {i0, i1, i2, i3, i4, i5};
        float t1[2][1][3] = {i0 * 2, i1 * 2, i2 * 2, i3 * 2, i4 * 2, i5 * 2};
        auto v = v_concat<0>(t0, t1);
        auto mv = v_concat<-3>(t0, t1);
        static_assert(std::is_same_v<dimension_t<decltype(v)>, shape_idx::shape<4,1,3>>);
        static_assert(std::is_same_v<dimension_t<decltype(mv)>, shape_idx::shape<4,1,3>>);
        utls::for_range_i<12>(
            [&](auto i)
            {
                assert(_get<i>(v) == concat213by213aixs0[i]);
            });
    }

    {
        float t0[2][1][3] = {i0, i1, i2, i3, i4, i5};
        float t1[2][1][3] = {i0 * 2, i1 * 2, i2 * 2, i3 * 2, i4 * 2, i5 * 2};
        auto v = v_concat<2>(t0, t1);
        auto mv = v_concat<-1>(t0, t1);
        // repr(v);
        static_assert(std::is_same_v<dimension_t<decltype(v)>, shape_idx::shape<2,1,6>>);
        static_assert(std::is_same_v<dimension_t<decltype(mv)>, shape_idx::shape<2,1,6>>);
        utls::for_range_i<12>(
            [&](auto i)
            {
                assert(_get<i>(v) == concat213by213aixs2[i]);
            });
    }

    {
        float t0[2][1][3] = {i0, i1, i2, i3, i4, i5};
        float t1[2][1][3] = {i0 * 2, i1 * 2, i2 * 2, i3 * 2, i4 * 2, i5 * 2};
        auto cv = x_concat<1>(t0, t1);
        auto cvc = x_concat<1>(cv, t0);
        static_assert(std::is_same_v<dimension_t<decltype(cv)>, shape_idx::shape<2,2,3>>);
        utls::for_range_i<shape_idx::prod_v<dimension_t<decltype(cvc)>>>(
            [&](auto i)
            {
                assert(_get<i>(cvc) == concat213by213by213aixs1[i]);
            });
    }
}