#include "view_concatenateT.hpp"
#include <cassert>
#include "mpl/tensor.hpp"
#include "mpl/utls/for_range_i.hpp"
#include "mpl/op_logic.hpp"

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
    static const float concat213by213aixs1[2][2][3] = {0, 1, 2, 0, 2, 4, 3, 4, 5, 6, 8, 10};
    /*
    np.concat((aa,bb),axis=1).flatten()
    #array([ 0,  1,  2,  3,  4,  5,  0,  2,  4,  6,  8, 10])
    */
    static const float concat213by213aixs0[4][1][3] = {0, 1, 2, 3, 4, 5, 0, 2, 4, 6, 8, 10};
    /*
    np.concat((aa,bb),axis=2).flatten()
    #array([ 0,  1,  2,  0,  2,  4,  3,  4,  5,  6,  8, 10])
    */
    static const float concat213by213aixs2[2][1][6] = {0, 1, 2, 0, 2, 4, 3, 4, 5, 6, 8, 10};

    /*
    dd = np.concat((cc,aa),axis=1)
    dd.raval()
    #array([ 0,  1,  2,  0,  2,  4,  0,  1,  2,  3,  4,  5,  6,  8, 10,  3,  4,
        5])
    */
    static const float concat213by213by213aixs1[2][3][3] = {0, 1, 2, 0, 2, 4, 0, 1, 2, 3, 4, 5, 6, 8, 10, 3, 4, 5};

    /*
    np.concat((cc,cc),axis=1).ravel()
    #array([ 0,  1,  2,  0,  2,  4,  0,  1,  2,  0,  2,  4,  3,  4,  5,  6,  8,
    #   10,  3,  4,  5,  6,  8, 10])
     */
    static const float nest_concat[2][4][3] = {0, 1, 2, 0, 2, 4, 0, 1, 2, 0, 2, 4, 3, 4, 5, 6, 8,
                                               10, 3, 4, 5, 6, 8, 10};

    using T213 = tensor<float, shape_idx::shape<2, 1, 3>>;
    using T233 = tensor<float, shape_idx::shape<2, 3, 3>>;

    static_assert(std::is_same_v<shape_idx::shape<2, 4, 3>, views::concatenate_result_shape_t<T213, T233, 1>>);
    static_assert(std::is_same_v<shape_idx::shape<2, 4, 3>, views::concatenate_result_shape_t<T213, T233, -2>>);
} // namespace concatenateT_test_data

void test_concatenate()
{
    using namespace concatenateT_test_data;
    using namespace operators::pipes;

    {
        float t0[2][1][3] = {i0, i1, i2, i3, i4, i5};
        float t1[2][1][3] = {i0 * 2, i1 * 2, i2 * 2, i3 * 2, i4 * 2, i5 * 2};
        auto cv = x_Concat<1>(t0, t1);
        auto mcv = x_Concat<-2>(t0, t1);
        static_assert(std::is_same_v<dimension_t<decltype(cv)>, shape_idx::shape<2, 2, 3>>);
        static_assert(std::is_same_v<dimension_t<decltype(mcv)>, shape_idx::shape<2, 2, 3>>);
        assert(logic::allclose(cv, concat213by213aixs1));
        assert(logic::allclose(mcv, concat213by213aixs1));
    }

    {
        float t0[2][1][3] = {i0, i1, i2, i3, i4, i5};
        float t1[2][1][3] = {i0 * 2, i1 * 2, i2 * 2, i3 * 2, i4 * 2, i5 * 2};
        auto x = x_Concat<1>(x_Concat<1>(t0, t1), x_Concat<-2>(t0, t1));
        assert(logic::allclose(x, nest_concat));
    }

    {
        float t0[2][1][3] = {i0, i1, i2, i3, i4, i5};
        float t1[2][1][3] = {i0 * 2, i1 * 2, i2 * 2, i3 * 2, i4 * 2, i5 * 2};
        auto cv = t0 | x_Concat<1>(t1);
        auto mcv = t0 | x_Concat<-2>(t1);
        static_assert(std::is_same_v<dimension_t<decltype(cv)>, shape_idx::shape<2, 2, 3>>);
        static_assert(std::is_same_v<dimension_t<decltype(mcv)>, shape_idx::shape<2, 2, 3>>);
        assert(logic::allclose(cv, concat213by213aixs1));
        assert(logic::allclose(mcv, concat213by213aixs1));
    }

    {
        float t0[2][1][3] = {i0, i1, i2, i3, i4, i5};
        float t1[2][1][3] = {i0 * 2, i1 * 2, i2 * 2, i3 * 2, i4 * 2, i5 * 2};
        auto x = x_Concat<1>(t0, t1) | x_Concat<1>(x_Concat<-2>(t0, t1));//nesting
        assert(logic::allclose(x, nest_concat));
    }

    {
        float t0[2][1][3] = {i0, i1, i2, i3, i4, i5};
        float t1[2][1][3] = {i0 * 2, i1 * 2, i2 * 2, i3 * 2, i4 * 2, i5 * 2};
        auto cv = t0 | x_concat<1>(t1);
        static_assert(std::is_same_v<dimension_t<decltype(cv)>, shape_idx::shape<2, 2, 3>>);
        assert(logic::allclose(cv, concat213by213aixs1));
    }

    {
        float t0[2][1][3] = {i0, i1, i2, i3, i4, i5};
        float t1[2][1][3] = {i0 * 2, i1 * 2, i2 * 2, i3 * 2, i4 * 2, i5 * 2};
        auto v = v_Concat<1>(t0, t1);
        static_assert(std::is_same_v<dimension_t<decltype(v)>, shape_idx::shape<2, 2, 3>>);
        assert(logic::allclose(v, concat213by213aixs1));
    }

    {
        float t0[2][1][3] = {i0, i1, i2, i3, i4, i5};
        float t1[2][1][3] = {i0 * 2, i1 * 2, i2 * 2, i3 * 2, i4 * 2, i5 * 2};
        auto v = t0 | v_Concat<1>(t1);
        static_assert(std::is_same_v<dimension_t<decltype(v)>, shape_idx::shape<2, 2, 3>>);
        assert(logic::allclose(v, concat213by213aixs1));
    }

    {
        float t0[2][1][3] = {i0, i1, i2, i3, i4, i5};
        float t1[2][1][3] = {i0 * 2, i1 * 2, i2 * 2, i3 * 2, i4 * 2, i5 * 2};
        auto v = v_Concat<0>(t0, t1);
        auto mv = v_Concat<-3>(t0, t1);
        static_assert(std::is_same_v<dimension_t<decltype(v)>, shape_idx::shape<4, 1, 3>>);
        static_assert(std::is_same_v<dimension_t<decltype(mv)>, shape_idx::shape<4, 1, 3>>);
        assert(logic::allclose(v, concat213by213aixs0));
    }

    {
        float t0[2][1][3] = {i0, i1, i2, i3, i4, i5};
        float t1[2][1][3] = {i0 * 2, i1 * 2, i2 * 2, i3 * 2, i4 * 2, i5 * 2};
        auto v = t0 | v_Concat<0>(t1);
        auto mv = t0 | v_Concat<-3>(t1);
        static_assert(std::is_same_v<dimension_t<decltype(v)>, shape_idx::shape<4, 1, 3>>);
        static_assert(std::is_same_v<dimension_t<decltype(mv)>, shape_idx::shape<4, 1, 3>>);
        assert(logic::allclose(v, concat213by213aixs0));
    }

    {
        float t0[2][1][3] = {i0, i1, i2, i3, i4, i5};
        float t1[2][1][3] = {i0 * 2, i1 * 2, i2 * 2, i3 * 2, i4 * 2, i5 * 2};
        auto v = v_Concat<2>(t0, t1);
        auto mv = v_Concat<-1>(t0, t1);
        // repr(v);
        static_assert(std::is_same_v<dimension_t<decltype(v)>, shape_idx::shape<2, 1, 6>>);
        static_assert(std::is_same_v<dimension_t<decltype(mv)>, shape_idx::shape<2, 1, 6>>);
        assert(logic::allclose(v, concat213by213aixs2));
    }

    {
        float t0[2][1][3] = {i0, i1, i2, i3, i4, i5};
        float t1[2][1][3] = {i0 * 2, i1 * 2, i2 * 2, i3 * 2, i4 * 2, i5 * 2};
        auto cv = x_Concat<1>(t0, t1);
        auto cvc = x_Concat<1>(cv, t0);
        static_assert(std::is_same_v<dimension_t<decltype(cv)>, shape_idx::shape<2, 2, 3>>);
        assert(logic::allclose(cvc, concat213by213by213aixs1));
    }
}