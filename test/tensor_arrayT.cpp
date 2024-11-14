#include <iostream>
#include <cassert>
#include <format>
// #include <initializer_list>

#include "tensor_arrayT.hpp"
#include "mpl/tensor.hpp"
#include "mpl/op_math.hpp"
#include "mpl/utls/for_range_i.hpp"

#define CDA0 {i0, i1, i2, i3, i4, i5}
#define CDA1 {i0 * 2, i1 * 2, i2 * 2, i3 * 2, i4 * 2, i5 * 2}
#define DA0 {da0[0], da0[1], da0[2], da0[3], da0[4], da0[5]}
#define DA1 {da1[0], da1[1], da1[2], da1[3], da1[4], da1[5]}
#define VV0 {i0, i1, i2}

using namespace cpie::mpl;

namespace arrayT_test_data
{
    // static only-in-this-file data for testing
    // constexpr static const std::initializer_list<float> row_major = {0, 1, 2, 3, 10, 11, 12, 13, 20, 21, 22, 23, 100, 101, 102, 103, 110, 111, 112, 113, 120, 121, 122, 123};
    static const float row_major[24] = {0, 1, 2, 3, 10, 11, 12, 13, 20, 21, 22, 23, 100, 101, 102, 103, 110, 111, 112, 113, 120, 121, 122, 123};

    static const int i0 = 0, i1 = 1, i2 = 2, i3 = 3, i4 = 4, i5 = 5;
    static const float da0[6] = {i0, i1, i2, i3, i4, i5};
    static const float da1[6] = {i0 * 2, i1 * 2, i2 * 2, i3 * 2, i4 * 2, i5 * 2};
    static const float add[6] = {i0 * 3, i1 * 3, i2 * 3, i3 * 3, i4 * 3, i5 * 3};
    static const float sub[6] = {-i0, -i1, -i2, -i3, -i4, -i5};
    static const float div[6] = {0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f};
    static const float vv0[3] = {i0, i1, i2};

    using CT23 = const float[2][3];
    using T234 = float[2][3][4];
    using T213 = float[2][1][3];
    using T3 = float[3];
    using T1 = float[1];
    using TD1 = double[1];

    static_assert(std::is_same_v<value_type_t<CT23>, float>);
    static_assert(std::is_same_v<value_type_t<TD1>, double>);
    static_assert(is_const_v<CT23>);
    static_assert(!is_expression_v<CT23>);
    static_assert(!is_expression_v<T234>);
    static_assert(!is_view_v<T234>);
} // namespace tensorT_test_data

static void test_const()
{
    using namespace arrayT_test_data;
    CT23 da0 = CDA0;
    using shape = dimension_t<CT23>;
    std::cout << type_name<CT23> << std::endl;
    std::cout << type_name<float> << std::endl;
}

static void test_repr()
{
    using namespace arrayT_test_data;
    T213 add0 = DA0;
    repr(add0);
}

static void test_name()
{
    using namespace arrayT_test_data;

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

static void s_b_o_213f_213f()
{
    using namespace arrayT_test_data;
    {
        T213 add0 = DA0;
        T213 add1 = DA1;
        alg::inplace_shape_broadcasting_op<std::plus>(add0, add1);
        // concepts::Dimensional<T213>;
        std::cout << std::format("alg::inplace_shape_broadcasting_op<std::plus>({}, {})", (type_name<T213>), (type_name<T213>)) << std::endl;

        assert(_get<i0>(add0) == add[0]);
        assert(_get<i1>(add0) == add[1]);
        assert(_get<i2>(add0) == add[2]);
        assert(_get<i3>(add0) == add[3]);
        assert(_get<i4>(add0) == add[4]);
        assert(_get<i5>(add0) == add[5]);
    }
}

static void s_b_o_213f_1f()
{
    using namespace arrayT_test_data;
    {
        T213 bro2 = DA0;
        T1 scalar2(i5);
        alg::inplace_shape_broadcasting_op<std::plus>(bro2, scalar2);
        std::cout << std::endl;
        std::cout << std::format("alg::inplace_shape_broadcasting_op<std::plus>({}, {})", type_name<T213>, type_name<T1>) << std::endl;

        assert(_get<i0>(bro2) == (da0[0] + i5));
        assert(_get<i1>(bro2) == (da0[1] + i5));
        assert(_get<i2>(bro2) == (da0[2] + i5));
        assert(_get<i3>(bro2) == (da0[3] + i5));
        assert(_get<i4>(bro2) == (da0[4] + i5));
        assert(_get<i5>(bro2) == (da0[5] + i5));
    }
}

static void s_b_o_213f_scalar()
{
    using namespace arrayT_test_data;
    {
        T213 bro2 = DA0;
        alg::inplace_shape_broadcasting_op<std::plus>(bro2, i5);
        std::cout << std::endl;
        std::cout << std::format("alg::inplace_shape_broadcasting_op<std::plus>({}, {})", (type_name<T213>), get_type_name(i5)) << std::endl;

        assert(_get<i0>(bro2) == (da0[0] + i5));
        assert(_get<i1>(bro2) == (da0[1] + i5));
        assert(_get<i2>(bro2) == (da0[2] + i5));
        assert(_get<i3>(bro2) == (da0[3] + i5));
        assert(_get<i4>(bro2) == (da0[4] + i5));
        assert(_get<i5>(bro2) == (da0[5] + i5));
    }
}

static void s_b_o_213f_3f_vec3f()
{
    using namespace arrayT_test_data;
    {
        T213 bro1 = DA0;
        cpie::mpl::vec3f v1(vv0);
        alg::inplace_shape_broadcasting_op<std::plus>(bro1, v1);
        std::cout << std::endl;
        std::cout << std::format("alg::inplace_shape_broadcasting_op<std::plus>({}, {})", type_name<T213>, get_type_name(v1)) << std::endl;

        assert(_get<i0>(bro1) == (da0[0] + i0));
        assert(_get<i1>(bro1) == (da0[1] + i1));
        assert(_get<i2>(bro1) == (da0[2] + i2));
        assert(_get<i3>(bro1) == (da0[3] + i0));
        assert(_get<i4>(bro1) == (da0[4] + i1));
        assert(_get<i5>(bro1) == (da0[5] + i2));
    }
}

static void s_b_o_213f_3f()
{
    using namespace arrayT_test_data;
    {
        T213 bro0 = DA0;
        T3 v0 = VV0;
        alg::inplace_shape_broadcasting_op<std::plus>(bro0, v0);
        std::cout << std::endl;
        std::cout << std::format("alg::inplace_shape_broadcasting_op<std::plus>({}, {})", get_type_name(bro0), get_type_name(v0)) << std::endl;

        assert(_get<i0>(bro0) == (da0[0] + i0));
        assert(_get<i1>(bro0) == (da0[1] + i1));
        assert(_get<i2>(bro0) == (da0[2] + i2));
        assert(_get<i3>(bro0) == (da0[3] + i0));
        assert(_get<i4>(bro0) == (da0[4] + i1));
        assert(_get<i5>(bro0) == (da0[5] + i2));
    }
}

static void s_b_o_1f_1f()
{
    using namespace arrayT_test_data;
    {
        T1 scalar0(i5);
        T1 scalar1(i5);
        alg::inplace_shape_broadcasting_op<std::plus>(scalar0, scalar1);
        std::cout << std::endl;
        std::cout << std::format("alg::inplace_shape_broadcasting_op<std::plus>({}, {})", get_type_name(scalar0), get_type_name(scalar1)) << std::endl;
        assert((_get<i0>(scalar0)) == (i5 + i5));
    }
}

static void s_b_o_1f_1d()
{
    using namespace arrayT_test_data;
    {
        T1 scalar3(i5);
        TD1 scalar4(i5);
        alg::inplace_shape_broadcasting_op<std::plus>(scalar3, scalar4);
        std::cout << std::endl;
        std::cout << std::format("alg::inplace_shape_broadcasting_op<std::plus>({}, {})", get_type_name(scalar3), get_type_name(scalar4)) << std::endl;
        assert((_get<i0>(scalar3)) == (i5 + i5));
    }
}

static void s_b_o_1f_scalar()
{
    using namespace arrayT_test_data;
    {
        T1 scalar3(i5);
        alg::inplace_shape_broadcasting_op<std::plus>(scalar3, i5);
        std::cout << std::endl;
        std::cout << std::format("alg::inplace_shape_broadcasting_op<std::plus>({}, {})", get_type_name(scalar3), get_type_name(i5)) << std::endl;
        assert((_get<i0>(scalar3)) == (i5 + i5));
    }
}

static void i_e_w_o_213f_213f()
{
    using namespace arrayT_test_data;
    {
        T213 add0 = DA0;
        T213 add1 = DA1;
        alg::inplace_element_wise_op<std::plus>(add0, add1);
        std::cout << std::endl;
        std::cout << std::format("alg::inplace_element_wise_op<std::plus>({}, {})", get_type_name(add0), get_type_name(add1)) << std::endl;

        assert(_get<i0>(add0) == add[0]);
        assert(_get<i1>(add0) == add[1]);
        assert(_get<i2>(add0) == add[2]);
        assert(_get<i3>(add0) == add[3]);
        assert(_get<i4>(add0) == add[4]);
        assert(_get<i5>(add0) == add[5]);
    }
}

static void i_e_w_o_1f_1f()
{
    using namespace arrayT_test_data;
    {
        T1 scalar0(i5);
        T1 scalar1(i5);
        alg::inplace_element_wise_op<std::plus>(scalar0, scalar1);
        std::cout << std::endl;
        std::cout << std::format("alg::inplace_element_wise_op<std::plus>({}, {})", get_type_name(scalar0), get_type_name(scalar1)) << std::endl;
        assert((_get<i0>(scalar0)) == (i5 + i5));
    }
}

static void i_s_b_o_213f_scalar()
{
    using namespace arrayT_test_data;
    {
        T213 bro = DA0;
        alg::inplace_shape_broadcasting_op<std::plus>(bro, 2);
        std::cout << std::endl;
        std::cout << std::format("alg::inplace_shape_broadcasting_op<std::plus>({}, {})", get_type_name(bro), get_type_name(2)) << std::endl;

        assert(_get<i0>(bro) == (da0[0] + 2));
        assert(_get<i1>(bro) == (da0[1] + 2));
        assert(_get<i2>(bro) == (da0[2] + 2));
        assert(_get<i3>(bro) == (da0[3] + 2));
        assert(_get<i4>(bro) == (da0[4] + 2));
        assert(_get<i5>(bro) == (da0[5] + 2));
    }
}

static void s_b_o_213f_1d()
{
    using namespace arrayT_test_data;
    {
        T213 bro = DA0;
        TD1 scalar4(i2);

        alg::inplace_shape_broadcasting_op<std::plus>(bro, scalar4);
        std::cout << std::endl;
        std::cout << std::format("alg::inplace_shape_broadcasting_op<std::plus>({}, {})", get_type_name(bro), get_type_name(scalar4)) << std::endl;

        assert(_get<i0>(bro) == (da0[0] + 2));
        assert(_get<i1>(bro) == (da0[1] + 2));
        assert(_get<i2>(bro) == (da0[2] + 2));
        assert(_get<i3>(bro) == (da0[3] + 2));
        assert(_get<i4>(bro) == (da0[4] + 2));
        assert(_get<i5>(bro) == (da0[5] + 2));
    }
}

static void i_e_w_o_1f_1d()
{
    using namespace arrayT_test_data;
    {
        T1 scalar3(i5);
        TD1 scalar4(i5);
        alg::inplace_element_wise_op<std::plus>(scalar3, scalar4);
        std::cout << std::endl;
        std::cout << std::format("alg::inplace_element_wise_op<std::plus>({}, {})", get_type_name(scalar3), get_type_name(scalar4)) << std::endl;
        assert((_get<i0>(scalar3)) == (i5 + i5));
    }
}

static void i_e_w_o_neg()
{
    using namespace arrayT_test_data;
    T213 bro = {da0[0], da0[1], da0[2], da0[3], da0[4], da0[5]};
    alg::inplace_element_wise_op<std::negate>(bro);
    std::cout << std::endl;
    std::cout << std::format("alg::inplace_element_wise_op<std::negate>({})", get_type_name(bro)) << std::endl;
    assert(_get<i0>(bro) == (-da0[0]));
    assert(_get<i1>(bro) == (-da0[1]));
    assert(_get<i2>(bro) == (-da0[2]));
    assert(_get<i3>(bro) == (-da0[3]));
    assert(_get<i4>(bro) == (-da0[4]));
    assert(_get<i5>(bro) == (-da0[5]));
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
    s_b_o_213f_213f();
    s_b_o_213f_3f();
    s_b_o_213f_3f_vec3f();
    s_b_o_213f_1f();
    s_b_o_213f_1d();
    s_b_o_213f_scalar();
    s_b_o_1f_1f();
    s_b_o_1f_1d();
}

static void test_math()
{
    std::cout << std::endl;
    std::cout << "}----test_array_tensor_math----{" << std::endl;
    inplace_element_wise_op();
    shape_broadcasting_op();
}

void test_array()
{
    int a[][3] = {0, 1, 2};
    static_assert(shape_idx::equal_v<dimension_t<decltype(a)>, shape_idx::shape<1, 3>>);

    std::cout << std::endl;
    std::cout << "}----test_array----{" << std::endl;
    using namespace arrayT_test_data;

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
        T234 t0{0, 1, 2, 3, 10, 11, 12, 13, 20, 21, 22, 23, 100, 101, 102, 103, 110, 111, 112, 113, 120, 121, 122, 123};
        auto idx = cpie::mpl::shape_idx::map_indices_2_linear_v<dimension_t<T234>, 1, 1, 2>;
        assert(idx == 18);
        _set<1, 1, 2>(t0, 3.0f);
        assert((_get<1, 1, 2>(t0)) == 3.0f);
        // using linear add.
        _set<18>(t0, 5.0f);
        assert((_get<18>(t0)) == 5.0f);
        assert((_get<17>(t0)) == 111.0f);

        T213 bro = DA0;
        // _get<i1>(bro);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert((_get<i>(bro) == da0[i]));
            });

        {
            // traits _get _set....
            using namespace cpie::mpl;
            {
                traits::access<T234, 18>::set(t0, 99.0f);
                assert((traits::access<T234, 18>::get(t0)) == 99.0f);
                assert((traits::access<T234, 17>::get(t0)) == 111.0f);

                // shape<1> array

                using T1 = float[1];
                T1 t1(8.0);
                assert((traits::access<T1, 0>::get(t1)) == 8.0);
            }
        }

        using shape = traits::dimension<T213>::type;
        {
            T213 add0 = {da0[0], da0[1], da0[2], da0[3], da0[4], da0[5]};
            T213 add1 = {da1[0], da1[1], da1[2], da1[3], da1[4], da1[5]};
            assert((traits::access<T213, 4>::get(add0) == cpie::mpl::_get<4>(add0)));
        }
    }

    test_name();
    test_math();
    test_repr();
    test_const();
}
