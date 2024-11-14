#include <iostream>
#include <cassert>
#include <string>
#include <format>
#include <stdio.h>
#include "tensor_tensorT.hpp"
#include "mpl/op_math.hpp"
#include "mpl/alg.hpp"
#include "mpl/tensor.hpp"
#include "mpl/utls/for_range_i.hpp"
#include "mpl/alg.hpp"

using namespace cpie::mpl;

namespace tensorT_test_data
{
    // static only-in-this-file data for testing
    static const float row_major[24] = {0, 1, 2, 3, 10, 11, 12, 13, 20, 21, 22, 23, 100, 101, 102, 103, 110, 111, 112, 113, 120, 121, 122, 123};

    static const int i0 = 0, i1 = 1, i2 = 2, i3 = 3, i4 = 4, i5 = 5;
    static const float da0[6] = {i0, i1, i2, i3, i4, i5};
    static const float da1[6] = {i0 * 2, i1 * 2, i2 * 2, i3 * 2, i4 * 2, i5 * 2};
    static const float add[6] = {i0 * 3, i1 * 3, i2 * 3, i3 * 3, i4 * 3, i5 * 3};
    static const float sub[6] = {-i0, -i1, -i2, -i3, -i4, -i5};
    static const float div[6] = {0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f};
    static const float vv0[3] = {i0, i1, i2};
    static const float t2223addt213[24] = {0, 2, 4, 3, 11, 13, 15, 17, 25, 24, 26, 28, 100,
                                           102, 104, 103, 111, 113, 115, 117, 125, 124, 126, 128};

    using T2223 = tensor<float, shape_idx::shape<2, 2, 2, 3>>;
    using T213 = tensor<float, shape_idx::shape<2, 1, 3>>;
    using T3 = tensor<float, shape_idx::shape<3>>;
    using T1 = tensor<float, shape_idx::shape<1>>;
    using TD1 = tensor<double, shape_idx::shape<1>>;

    static_assert(!is_view_v<T213>);
    static_assert(!is_const_v<T213>);
    static_assert(is_contiguous_v<T213>);
    static_assert(!is_expression_v<T213>);
} // namespace tensorT_test_data

static void test_repr()
{
    using namespace tensorT_test_data;
    {
        using T = cpie::mpl::tensor<float, cpie::mpl::shape_idx::shape<2, 3, 4>>;
        T t0(row_major);
        repr(t0);
    }

    {
        using T = cpie::mpl::tensor<float, cpie::mpl::shape_idx::shape<2, 3, 2, 2>>;
        T t0(row_major);
        alg::inplace_shape_broadcasting_op<std::divides>(t0, 5);
        repr(t0);
    }

    {
        using T = cpie::mpl::tensor<float, cpie::mpl::shape_idx::shape<2, 3, 1, 2, 2>>;
        T t0(row_major);
        alg::inplace_shape_broadcasting_op<std::divides>(t0, 3);
        repr(t0);
    }

    {
        repr(6);
    }
}

static void test_static()
{
    using namespace shape_idx;
    // static_assert(equal_v<shape_from_array<int[3][5][6]>, shape<3, 5, 6>>);
}

static void test_identity()
{
    std::cout << "test_identity" << std::endl;
    auto i22 = x_identity<float, 2, 2>();
    utls::for_range_i<2>(
        [&](auto i)
        {
            assert((i22.get<i, i>() == 1.0f));
        });

    auto i5 = x_binary<std::multiplies>(x_identity<float, 5, 5, 5, 5, 5>(), 4);
    using T = decltype(i5);

    utls::for_range_i<5>(
        [&](auto i)
        {
            assert((_get<i, i, i, 0, 0>(i5) == 4));
            assert((_get<i, i, i, 1, 1>(i5) == 4));
            assert((_get<i, i, i, 2, 2>(i5) == 4));
            assert((_get<i, i, i, 3, 3>(i5) == 4));
            assert((_get<i, i, i, 4, 4>(i5) == 4));
        });
    std::cout << std::endl;
}

static void test_name()
{
    using namespace tensorT_test_data;

    std::cout << std::endl;
    std::cout << "}----test_tensor----{" << std::endl;
    const char *t0 = "dddd";
    std::cout << traits::type_name<TD1>::name() << std::endl;
    std::cout << type_name<int> << std::endl;
    std::cout << type_name<bool> << std::endl;
    std::cout << type_name<TD1> << std::endl;
    std::cout << type_name<T3> << std::endl;
    std::cout << type_name<T213> << std::endl;
    std::cout << type_name<shape_idx::shape<3, 4, 5>> << std::endl;
}

static void s_b_o_2223f_213f()
{
    using namespace tensorT_test_data;
    {
        T2223 op0(row_major);
        T213 add0(da0);
        alg::inplace_shape_broadcasting_op<std::plus>(op0, add0);
        std::cout << std::format("alg::inplace_shape_broadcasting_op<std::plus>({}, {})", (type_name<T2223>), (type_name<T213>)) << std::endl;
        utls::for_range_i<24>(
            [&](auto i)
            {
                assert(_get<i>(op0) == t2223addt213[i]);
            });
    }
}

static void s_b_o_213f_213f()
{
    using namespace tensorT_test_data;
    {
        T213 add0(da0);
        T213 add1(da1);
        alg::inplace_shape_broadcasting_op<std::plus>(add0, add1);
        // concepts::Dimensional<T213>;
        std::cout << std::endl;
        std::cout << std::format("alg::inplace_shape_broadcasting_op<std::plus>({}, {})", (type_name<T213>), (type_name<T213>)) << std::endl;

        assert(add0.get<i0>() == add[0]);
        assert(add0.get<i1>() == add[1]);
        assert(add0.get<i2>() == add[2]);
        assert(add0.get<i3>() == add[3]);
        assert(add0.get<i4>() == add[4]);
        assert(add0.get<i5>() == add[5]);
    }
}

static void s_b_o_213f_1f()
{
    using namespace tensorT_test_data;
    {
        T213 bro2(da0);
        T1 scalar2({i5});
        alg::inplace_shape_broadcasting_op<std::plus>(bro2, scalar2);
        std::cout << std::endl;
        std::cout << std::format("alg::inplace_shape_broadcasting_op<std::plus>({}, {})", type_name<T213>, type_name<T1>) << std::endl;

        assert(bro2.get<i0>() == (da0[0] + i5));
        assert(bro2.get<i1>() == (da0[1] + i5));
        assert(bro2.get<i2>() == (da0[2] + i5));
        assert(bro2.get<i3>() == (da0[3] + i5));
        assert(bro2.get<i4>() == (da0[4] + i5));
        assert(bro2.get<i5>() == (da0[5] + i5));
    }
}

static void s_b_o_213f_scalar()
{
    using namespace tensorT_test_data;
    {
        T213 bro2(da0);
        alg::inplace_shape_broadcasting_op<std::plus>(bro2, i5);
        std::cout << std::endl;
        std::cout << std::format("alg::inplace_shape_broadcasting_op<std::plus>({}, {})", type_name<T213>, get_type_name(i5)) << std::endl;

        assert(bro2.get<i0>() == (da0[0] + i5));
        assert(bro2.get<i1>() == (da0[1] + i5));
        assert(bro2.get<i2>() == (da0[2] + i5));
        assert(bro2.get<i3>() == (da0[3] + i5));
        assert(bro2.get<i4>() == (da0[4] + i5));
        assert(bro2.get<i5>() == (da0[5] + i5));
    }
}

static void s_b_o_213f_3f_Point3f()
{
    using namespace tensorT_test_data;
    {
        T213 bro1(da0);
        cpie::mpl::vec3f v1(vv0);
        alg::inplace_shape_broadcasting_op<std::plus>(bro1, v1);
        std::cout << std::endl;
        std::cout << std::format("alg::inplace_shape_broadcasting_op<std::plus>({}, {})", type_name<T213>, get_type_name(v1)) << std::endl;

        assert(bro1.get<i0>() == (da0[0] + i0));
        assert(bro1.get<i1>() == (da0[1] + i1));
        assert(bro1.get<i2>() == (da0[2] + i2));
        assert(bro1.get<i3>() == (da0[3] + i0));
        assert(bro1.get<i4>() == (da0[4] + i1));
        assert(bro1.get<i5>() == (da0[5] + i2));
    }
}

static void s_b_o_213f_3f()
{
    using namespace tensorT_test_data;
    {
        T213 bro0(da0);
        T3 v0(vv0);
        alg::inplace_shape_broadcasting_op<std::plus>(bro0, v0);
        std::cout << std::endl;
        std::cout << std::format("alg::inplace_shape_broadcasting_op<std::plus>({}, {})", get_type_name(bro0), get_type_name(v0)) << std::endl;

        assert(bro0.get<i0>() == (da0[0] + i0));
        assert(bro0.get<i1>() == (da0[1] + i1));
        assert(bro0.get<i2>() == (da0[2] + i2));
        assert(bro0.get<i3>() == (da0[3] + i0));
        assert(bro0.get<i4>() == (da0[4] + i1));
        assert(bro0.get<i5>() == (da0[5] + i2));
    }
}

static void s_b_o_1f_1f()
{
    using namespace tensorT_test_data;
    {
        T1 scalar0({i5});
        T1 scalar1({i5});
        alg::inplace_shape_broadcasting_op<std::plus>(scalar0, scalar1);
        std::cout << std::endl;
        std::cout << std::format("alg::inplace_shape_broadcasting_op<std::plus>({}, {})", get_type_name(scalar0), get_type_name(scalar1)) << std::endl;
        assert((scalar0.get<i0>()) == (i5 + i5));
    }
}

static void s_b_o_1f_1d()
{
    using namespace tensorT_test_data;
    {
        T1 scalar3({i5});
        TD1 scalar4({i5});
        alg::inplace_shape_broadcasting_op<std::plus>(scalar3, scalar4);
        std::cout << std::endl;
        std::cout << std::format("alg::inplace_shape_broadcasting_op<std::plus>({}, {})", get_type_name(scalar3), get_type_name(scalar4)) << std::endl;
        assert((scalar3.get<i0>()) == (i5 + i5));
    }
}

static void s_b_o_1f_scalar()
{
    using namespace tensorT_test_data;
    {
        T1 scalar3({i5});
        alg::inplace_shape_broadcasting_op<std::plus>(scalar3, i5);
        std::cout << std::endl;
        std::cout << std::format("alg::inplace_shape_broadcasting_op<std::plus>({}, {})", get_type_name(scalar3), get_type_name(i5)) << std::endl;
        assert((scalar3.get<i0>()) == (i5 + i5));
    }
}

static void i_e_w_o_213f_213f()
{
    using namespace tensorT_test_data;
    {
        T213 add0(da0);
        T213 add1(da1);
        alg::inplace_element_wise_op<std::plus>(add0, add1);
        std::cout << std::endl;
        std::cout << std::format("alg::inplace_element_wise_op<std::plus>({}, {})", get_type_name(add0), get_type_name(add1)) << std::endl;

        assert(add0.get<i0>() == add[0]);
        assert(add0.get<i1>() == add[1]);
        assert(add0.get<i2>() == add[2]);
        assert(add0.get<i3>() == add[3]);
        assert(add0.get<i4>() == add[4]);
        assert(add0.get<i5>() == add[5]);
    }
}

static void i_e_w_o_1f_1f()
{
    using namespace tensorT_test_data;
    {
        T1 scalar0({i5});
        T1 scalar1({i5});
        alg::inplace_element_wise_op<std::plus>(scalar0, scalar1);
        std::cout << std::endl;
        std::cout << std::format("alg::inplace_element_wise_op<std::plus>({}, {})", get_type_name(scalar0), get_type_name(scalar1)) << std::endl;
        assert((scalar0.get<i0>()) == (i5 + i5));
    }
}

static void i_s_b_o_213f_scalar()
{
    using namespace tensorT_test_data;
    {
        T213 bro(da0);
        alg::inplace_shape_broadcasting_op<std::plus>(bro, 2);
        std::cout << std::endl;
        std::cout << std::format("alg::inplace_shape_broadcasting_op<std::plus>({}, {})", get_type_name(bro), get_type_name(2)) << std::endl;

        assert(bro.get<i0>() == (da0[0] + 2));
        assert(bro.get<i1>() == (da0[1] + 2));
        assert(bro.get<i2>() == (da0[2] + 2));
        assert(bro.get<i3>() == (da0[3] + 2));
        assert(bro.get<i4>() == (da0[4] + 2));
        assert(bro.get<i5>() == (da0[5] + 2));
    }
}

static void s_b_o_213f_1d()
{
    using namespace tensorT_test_data;
    {
        T213 bro(da0);
        TD1 scalar4({i2});
        alg::inplace_shape_broadcasting_op<std::plus>(bro, scalar4);
        std::cout << std::endl;
        std::cout << std::format("alg::inplace_shape_broadcasting_op<std::plus>({}, {})", get_type_name(bro), get_type_name(scalar4)) << std::endl;

        assert(bro.get<i0>() == (da0[0] + 2));
        assert(bro.get<i1>() == (da0[1] + 2));
        assert(bro.get<i2>() == (da0[2] + 2));
        assert(bro.get<i3>() == (da0[3] + 2));
        assert(bro.get<i4>() == (da0[4] + 2));
        assert(bro.get<i5>() == (da0[5] + 2));
    }
}

static void i_e_w_o_1f_1d()
{
    using namespace tensorT_test_data;
    {
        T1 scalar3({i5});
        TD1 scalar4({i5});
        alg::inplace_element_wise_op<std::plus>(scalar3, scalar4);
        std::cout << std::endl;
        std::cout << std::format("alg::inplace_element_wise_op<std::plus>({}, {})", get_type_name(scalar3), get_type_name(scalar4)) << std::endl;
        assert((scalar3.get<i0>()) == (i5 + i5));
    }
}

static void i_e_w_o_neg()
{
    using namespace tensorT_test_data;
    T213 bro(da0);
    alg::inplace_element_wise_op<std::negate>(bro);
    std::cout << std::endl;
    std::cout << std::format("alg::inplace_element_wise_op<std::negate>({})", get_type_name(bro)) << std::endl;
    assert(bro.get<i0>() == (-da0[0]));
    assert(bro.get<i1>() == (-da0[1]));
    assert(bro.get<i2>() == (-da0[2]));
    assert(bro.get<i3>() == (-da0[3]));
    assert(bro.get<i4>() == (-da0[4]));
    assert(bro.get<i5>() == (-da0[5]));
}

static void inplace_element_wise_op()
{
    std::cout << std::endl;
    std::cout << "}----inplace_element_wise_op-----{" << std::endl;
    // binary op
    i_e_w_o_213f_213f();
    i_s_b_o_213f_scalar();
    i_e_w_o_1f_1f();
    i_e_w_o_1f_1d();

    // unary op
    i_e_w_o_neg();
}

static void shape_broadcasting_op()
{
    std::cout << std::endl;
    std::cout << "}----broadcasting_op-----{" << std::endl;
    s_b_o_2223f_213f();
    s_b_o_213f_213f();
    s_b_o_213f_3f();
    s_b_o_213f_3f_Point3f();
    s_b_o_213f_1f();
    s_b_o_213f_1d();
    s_b_o_213f_scalar();
    s_b_o_1f_1f();
    s_b_o_1f_1d();
}

static void test_math()
{
    std::cout << std::endl;
    std::cout << "}----test_tensor_math----{" << std::endl;
    inplace_element_wise_op();
    shape_broadcasting_op();
}

void test_tensor()
{
    std::cout << std::endl;
    std::cout << "}----test_tensor----{" << std::endl;
    {
        /*row major <2,3,4>*/
        /* float row_major[24] = {
              0,  1,  2,  3,
             10, 11, 12, 13,
             20, 21, 22, 23,

            100,101,102,103,
            110,111,112,113,
            120,121,122,123};
        */
        const float row_major[24] = {0, 1, 2, 3, 10, 11, 12, 13, 20, 21, 22, 23, 100, 101, 102, 103, 110, 111, 112, 113, 120, 121, 122, 123};
        using T = cpie::mpl::tensor<float, cpie::mpl::shape_idx::shape<2, 3, 4>>;
        T t0(row_major);
        auto idx = cpie::mpl::shape_idx::map_indices_2_linear_v<T::shape, 1, 1, 2>;
        assert(idx == 18);
        _set<1, 1, 2>(t0, 3.0f);
        assert((_get<1, 1, 2>(t0)) == 3.0f);
        assert((get<-1, 1, -2>(t0)) == 3.0f);

        _set<shape_idx::shape<1, 1, 2>>(t0, 5.0f);
        assert((_get<shape_idx::shape<1, 1, 2>>(t0)) == 5.0f);

        // using linear add.
        t0.set<18>(5.0f);
        assert((t0.get<18>()) == 5.0f);
        assert((get<-6>(t0)) == 5.0f);
        assert((t0.get<17>()) == 111.0f);
        assert((get<-7>(t0)) == 111.0f);

        _set<shape_idx::shape<18>>(t0, 7.0f);
        assert((_get<shape_idx::shape<18>>(t0)) == 7.0f);
        assert((_get<shape_idx::shape<17>>(t0)) == 111.0f);

        // traits _get _set....
        using namespace cpie::mpl;
        {
            traits::access<T, 18>::set(t0, 99.0f);
            assert((traits::access<T, 18>::get(t0)) == 99.0f);
            assert((traits::access<T, 17>::get(t0)) == 111.0f);

            // numeric_scalar_value
            assert((traits::access<float, 0>::get(5)) == 5);
            assert((traits::access<float, 1>::get(5)) == 5);
            assert((_get<0>(5)) == 5);

            // shape<1> scalar
            using T1 = cpie::mpl::tensor<float, cpie::mpl::shape_idx::shape<1>>;
            T1 t1({8.0});
            assert((traits::access<T1, 0>::get(t1)) == 8.0);
        }
    }

    using namespace tensorT_test_data;
    using shape = traits::dimension<T213>::type;
    {
        static_assert(shape_idx::equal_v<shape, shape>);
        static_assert(shape_idx::prod_v<shape> == 6);
        T213 add0(da0);
        T213 add1(da1);
        assert((traits::access<T213, 4>::get(add0) == cpie::mpl::_get<4>(add0)));
        assert((traits::access<T213, 4>::get(add0) == cpie::mpl::get<-2>(add0)));
    }

    test_name();
    test_math();
    test_identity();
    test_repr();
}
