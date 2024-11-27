#include "view_transposeT.hpp"
#include <cassert>

#include "mpl/tensor.hpp"
#include "mpl/operation/logic/allclose.hpp"
#include "mpl/operators.hpp"
#include "mpl/utls/for_range_i.hpp"
#include "mpl/op_logic.hpp"

using namespace cpie::mpl;

namespace exp_transposeT_test_data
{
    // static only-in-this-file data for testing
    static const float row_major[24] = {0, 1, 2, 3, 10, 11, 12, 13, 20, 21, 22, 23, 100, 101, 102, 103, 110, 111, 112, 113, 120, 121, 122, 123};
    static const int i0 = 0, i1 = 1, i2 = 2, i3 = 3, i4 = 4, i5 = 5;

    static const float arr[2][3][4] = {0, 1, 2, 3, 10, 11, 12, 13, 20, 21, 22, 23, 100, 101, 102, 103, 110, 111, 112, 113, 120, 121, 122, 123};
    using T234 = float[2][3][4];
    static const float a432T[4][3][2] = {0, 100, 10, 110, 20, 120, 1, 101, 11, 111, 21, 121, 2, 102, 12, 112, 22, 122, 3, 103, 13, 113, 23, 123};
    static const float a243MT[2][4][3] = {0, 10, 20, 1, 11, 21, 2, 12, 22, 3, 13, 23, 100, 110, 120, 101, 111, 121, 102, 112, 122, 103, 113, 123};

    using T243 = tensor<float, shape_idx::shape<2, 4, 3>>;
    static const float a342T[24] = {0, 100, 3, 103, 12, 112, 21, 121, 1, 101, 10, 110, 13, 113, 22, 122, 2, 102, 11, 111, 20, 120, 23, 123};

    static const float arr23[2][3] = {i0, i1, i2, i3, i4, i5};
    using T23 = float[2][3];
    static const float a32[3][2] = {0, 3, 1, 4, 2, 5};

    static const float arr6[6] = {i0, i1, i2, i3, i4, i5};
    using T6 = float[6];
} // namespace exp_transposeT_test_data

static void test_transpose()
{
    using namespace exp_transposeT_test_data;
    using namespace operators::pipes;
    using namespace operators;

    {
        auto t432 = x_T(arr);
        assert(logic::allclose(t432, a432T));
        auto p = arr | x_T();
        assert(logic::allclose(t432, p));
    }

    { // nesting
        auto x = x_T(x_T(arr));
        assert(logic::allclose(x, arr));
        auto y = arr | x_T() | x_T();
        assert(logic::allclose(y, arr));
    }

    {
        auto x = arr | to_tensor();
        auto t432 = v_T(x);
        assert(logic::allclose(t432, a432T));
        auto p = x | v_T();
        assert(logic::allclose(t432, p));
    }

    {
        auto t = arr | to_tensor();
        auto x = v_T(v_T(t));
        assert(logic::all(x == arr));
        auto y = t | v_T() | v_T();
        assert(logic::all(y == t));
    }

    {
        auto t432 = x_MT(arr);
        assert(logic::allclose(t432, a243MT));
        auto p = arr | x_MT();
        assert(logic::allclose(t432, p));
    }

    {
        auto x = x_MT(x_MT(arr));
        assert(logic::all(x == arr));
        auto y = arr | x_MT() | x_MT();
        assert(logic::all(y == arr));
    }

    {
        auto x = arr | to_tensor();
        auto t432 = v_MT(x);
        assert(logic::allclose(t432, a243MT));
        auto p = x | v_MT();
        assert(logic::allclose(t432, p));
    }

    {
        auto t = arr | to_tensor();
        auto x = v_MT(v_MT(t));
        assert(logic::all(x == arr));
        auto y = t | v_MT() | v_MT();
        assert(logic::all(y == arr));
    }

    {
        T243 t243(row_major);
        auto t342 = x_T(t243);
        utls::for_range_i<24>(
            [&](auto i)
            {
                assert(get<i>(t342) == a342T[i]);
            });

        auto p = t243 | x_T();
        assert(logic::allclose(t342, p));
    }

    {
        T243 t243(row_major);
        auto t342 = v_T(t243);
        utls::for_range_i<24>(
            [&](auto i)
            {
                assert(get<i>(t342) == a342T[i]);
            });

        auto p = t243 | v_T();
        assert(logic::allclose(t342, p));
    }

    {
        auto t32 = x_T(arr23);
        assert(logic::allclose(t32, a32));
    }

    {
        auto x = arr23 | to_tensor();
        auto t32 = v_T(x);
        assert(logic::allclose(t32, a32));
    }

    {
        auto t32 = x_MT(arr23);
        assert(logic::allclose(t32, a32));
    }

    {
        auto t32 = v_MT(arr23);
        assert(logic::allclose(t32, a32));
    }

    {
        auto t6 = x_T(arr6);
        assert(logic::allclose(t6, arr6));
    }

    {
        auto t6 = v_T(arr6);
        assert(logic::allclose(t6, arr6));
    }

    {
        auto t6 = x_MT(arr6);
        assert(logic::allclose(t6, arr6));
    }

    {
        auto t6 = v_MT(arr6);
        assert(logic::allclose(t6, arr6));
    }

    {
        auto t6 = v_MT(v_MT(arr6));
    }

    {
        auto t6 = arr6 | v_MT() | v_MT();
    }
}

static void test_moveaxis()
{
    using namespace exp_transposeT_test_data;
    using namespace operators::pipes;
    using namespace operators;

    using From = shape_idx::axis_select<0, 1>;
    using To = shape_idx::axis_select<1, 2>;
    using moved_shape = shape_idx::shape<4, 2, 3>;
    const float moved[4][2][3] = {0, 10, 20, 100, 110, 120, 1, 11, 21, 101, 111, 121, 2,
                                  12, 22, 102, 112, 122, 3, 13, 23, 103, 113, 123};

    {
        auto x = x_moveaxis<From, To>(arr);
        assert(logic::allclose(x, moved));
        using T = decltype(x);
        static_assert(std::is_same_v<dimension_t<T>, moved_shape>);
    }

    {
        auto x = x_moveaxis<To, From>(x_moveaxis<From, To>(arr));
        assert(logic::all(x == arr));
    }

    {
        auto x = arr | x_moveaxis<From, To>();
        assert(logic::allclose(x, moved));
        using T = decltype(x);
        static_assert(std::is_same_v<dimension_t<T>, moved_shape>);
    }

    {
        auto _x = arr | to_tensor();
        auto x = v_moveaxis<From, To>(_x);
        assert(logic::allclose(x, moved));
        using T = decltype(x);
        static_assert(std::is_same_v<dimension_t<T>, moved_shape>);
    }

    {
        auto _x = arr | to_tensor();
        auto x = v_moveaxis<To, From>(v_moveaxis<From, To>(_x));
        assert(logic::all(x == arr));
        static_assert(std::is_same_v<dimension_t<decltype(x)>, dimension_t<decltype(arr)>>);
    }

    {
        auto _x = arr | to_tensor();
        auto x = _x | v_moveaxis<From, To>();
        assert(logic::allclose(x, moved));
        using T = decltype(x);
        static_assert(std::is_same_v<dimension_t<T>, moved_shape>);
    }

    {
        auto _x = arr | to_tensor();
        auto x = _x | v_moveaxis<From, To>() | v_moveaxis<To, From>();
        assert(logic::all(x == arr));
        static_assert(std::is_same_v<dimension_t<decltype(x)>, dimension_t<decltype(arr)>>);
    }
}

static void test_swap_axis()
{
    using namespace exp_transposeT_test_data;
    using namespace operators;
    using namespace operators::pipes;
    {
        auto x = x_swap_axis<1, 2>(arr);
        auto mt = x_MT(arr);
        assert(logic::all(x == mt));
    }

    {
        auto x = x_swap_axis<1, 2>(x_swap_axis<1, 2>(arr));
        assert(logic::all(x == arr));
    }

    {
        auto x = arr | x_swap_axis<1, 2>();
        auto mt = x_MT(arr);
        assert(logic::all(x == mt));
    }

    {
        auto x = arr | x_swap_axis<1, 2>() | x_swap_axis<1, 2>();
        assert(logic::all(x == arr));
    }

    {
        auto _x = arr | to_tensor();
        auto x = v_swap_axis<1, 2>(_x);
        auto mt = v_MT(arr);
        assert(logic::all(x == mt));
    }

    {
        auto _x = arr | to_tensor();
        auto x = _x | v_swap_axis<1, 2>() | v_swap_axis<1, 2>();
        assert(logic::all(x == arr));
    }
};

void test_view_transpose()
{
    std::cout << "}---------test_exp_transpose---------{" << std::endl;
    test_transpose();
    test_moveaxis();
}