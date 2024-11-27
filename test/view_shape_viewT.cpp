#include "view_shape_viewT.hpp"
#include <cassert>
#include "mpl/tensor.hpp"
#include "mpl/op_logic.hpp"

using namespace cpie::mpl;

namespace shape_viewT_test_data
{
    // static only-in-this-file data for testing
    static const float row_major[24] = {0, 1, 2, 3, 10, 11, 12, 13, 20, 21, 22, 23, 100, 101, 102, 103, 110, 111, 112, 113, 120, 121, 122, 123};

    using T423 = tensor<float, shape_idx::shape<4, 2, 3>>;

} // namespace tensorT_test_data

static void test_reshape()
{
    using namespace shape_viewT_test_data;
    using namespace cpie::mpl::views::shape_slc;
    using namespace operators::pipes;

    using shape243 = shape_idx::shape<2, 4, 3>;
    using shape342 = shape_idx::shape<3, 4, 2>;
    T423 t(row_major);
    // views::shape_view<T423, shape243> t243(t);
    auto t243 = v_reshape<shape243>(t);
    auto nesting = v_reshape<shape342>(v_reshape<shape243>(t));
    auto pt243 = t | v_reshape<shape243>();
    auto tt243 = v_reshape<2, 4, 3>(t);
    auto ct243 = x_reshape<shape243>(t);
    auto _ct243 = v_Reshape<shape_idx::ashape<2, -1, 3>>(t);
    auto _pct243 = t | v_Reshape<shape_idx::ashape<2, -1, 3>>();
    assert(logic::allclose(ct243, _ct243));
    assert(logic::allclose(ct243, _pct243));
    auto ctt243 = x_reshape<2, 4, 3>(t);
    assert(get<6>(t) == get<6>(t243));
    assert(get<6>(t) == get<6>(pt243));
    assert(get<6>(t) == get<6>(ct243));
    assert((get<shape_idx::map_linear_2_select_t<dimension_t<T423>, 6>>(t) == get<shape_idx::map_linear_2_select_t<shape243, 6>>(t243)));

    // v_slice after v_reshape
    {
        std::cout << "v_slice after v_reshape" << std::endl;
        using s0 = _lrange1<0>;
        using s1 = _lrangeN<0, 3, 2, 1>;
        using slices = _lranges<s0, s1, _lrange0>;

        auto reshape_view_slice = v_slice<slices>(t243);
        auto creshape_view_slice = x_slice<slices>(t243);

        utls::for_range_i<3>(
            [&](auto i)
            {
                assert((get<2, 1, i>(t) == get<1, 1, i>(t243)));
            });

        utls::for_range_i<3>(
            [&](auto i)
            {
                assert((get<0, 3, i>(reshape_view_slice) == get<0, 1, i>(t243)));
            });

        static_assert(!is_contiguous_v<decltype(reshape_view_slice)>);
        static_assert(is_view_v<decltype(reshape_view_slice)>);
        static_assert(!is_const_v<decltype(reshape_view_slice)>);
        static_assert(is_const_v<decltype(creshape_view_slice)>);
    }

    {
        std::cout << "v_slice after v_reshape indices" << std::endl;
        using s0 = _lrange1<0>;
        using s1 = _lrangeN<0, 3, 2, 1>;
        using slices = _lranges<s0, s1, _lrange0>;

        auto reshape_view_slice = v_slice<slices>(tt243);
        auto creshape_view_slice = x_slice<slices>(ctt243);

        utls::for_range_i<3>(
            [&](auto i)
            {
                assert((get<2, 1, i>(t) == get<1, 1, i>(tt243)));
            });

        utls::for_range_i<3>(
            [&](auto i)
            {
                assert((get<0, 3, i>(reshape_view_slice) == get<0, 1, i>(tt243)));
            });

        static_assert(!is_contiguous_v<decltype(reshape_view_slice)>);
        static_assert(is_view_v<decltype(reshape_view_slice)>);
        static_assert(!is_const_v<decltype(reshape_view_slice)>);
        static_assert(is_const_v<decltype(creshape_view_slice)>);
    }
    // contiguous v_slice after v_reshape
    {
        std::cout << "contiguous v_slice after v_reshape" << std::endl;
        using s0 = _lrange1<0>;
        using slices = _lranges<s0, _lrange0, _lrange0>;

        auto reshape_view_slice = v_slice<slices>(t243);
        auto creshape_view_slice = x_slice<slices>(t243);
        utls::for_range_i<12>(
            [&](auto i)
            {
                assert(get<i>(t243) == get<i>(reshape_view_slice));
            });

        static_assert(std::is_same_v<shape_idx::shape<1, 4, 3>, dimension_t<decltype(reshape_view_slice)>>);
        static_assert(is_contiguous_v<decltype(reshape_view_slice)>);
        static_assert(is_view_v<decltype(reshape_view_slice)>);
        static_assert(!is_const_v<decltype(reshape_view_slice)>);
        static_assert(is_const_v<decltype(creshape_view_slice)>);
    }
    // v_reshape after v_slice after v_reshape
    {
        using s0 = _lrange1<0>;
        using slices = _lranges<s0, _lrange0, _lrange0>;

        auto reshape_view_slice = v_slice<slices>(t243); // shape<1,4,3>
        auto creshape_view_slice = x_slice<slices>(t243);

        auto r_c_r223 = v_reshape<shape_idx::shape<2, 2, 3>>(reshape_view_slice);

        static_assert(std::is_same_v<shape_idx::shape<2, 2, 3>, decltype(r_c_r223)::shape>);

        static_assert(is_contiguous_v<decltype(r_c_r223)>);
        static_assert(is_view_v<decltype(r_c_r223)>);
        static_assert(!is_const_v<decltype(r_c_r223)>);
    }
    // array v_reshape v_slice
    {
        std::cout << "array v_reshape v_slice" << std::endl;
        float arr[2][3][4] = {0, 1, 2, 3, 10, 11, 12, 13, 20, 21, 22, 23, 100, 101, 102, 103, 110, 111, 112, 113, 120, 121, 122, 123};
        auto r423 = v_reshape<shape_idx::shape<4, 2, 3>>(arr);
        static_assert(std::is_same_v<shape_idx::shape<4, 2, 3>, decltype(r423)::shape>);
        assert((get<0, 1, 2>(r423) == 11));
        set<0, 1, 2>(r423, 6.0f);
        assert((get<0, 1, 2>(r423) == 6));
        // repr(r423);
        using s0 = _lrange1<0>;
        using slices = _lranges<s0, _lrange0, _lrange0>;
        auto sl = v_slice<slices>(r423);
        // repr(sl);
        static_assert(is_contiguous_v<decltype(sl)>);
        static_assert(is_view_v<decltype(sl)>);
        static_assert(!is_const_v<decltype(sl)>);
        auto r32 = v_reshape<shape_idx::shape<3, 2>>(sl);
        auto _r32 = v_Reshape<shape_idx::ashape<3, -1>>(sl);
        assert(logic::allclose(r32, _r32));
        // repr(r32);
        static_assert(is_contiguous_v<decltype(r32)>);
        static_assert(is_view_v<decltype(r32)>);
        static_assert(!is_const_v<decltype(r32)>);
        static_assert(!is_expression_v<decltype(r32)>);
        auto s2 = v_slice<_lranges<_lrange1<1>, _lrange0>>(r32);
        // repr(s2);
    }
}

static void test_expand_dims()
{
    using namespace shape_viewT_test_data;
    using namespace operators::pipes;

    {
        auto x = x_expand_dims<1, 2>(row_major);
        using test_shape = dimension_t<decltype(row_major)>;
        using expand_shape = dimension_t<decltype(x)>;
        using expected_expand_shape = shape_idx::shape<24, 1, 1>;
        static_assert(std::is_same_v<expand_shape, expected_expand_shape>);
        utls::for_range_i<24>(
            [&](auto i)
            {
                assert(get<i>(x) == row_major[i]);
            });
    }

    {
        auto x = row_major | x_expand_dims<1, 2>();
        using test_shape = dimension_t<decltype(row_major)>;
        using expand_shape = dimension_t<decltype(x)>;
        using expected_expand_shape = shape_idx::shape<24, 1, 1>;
        static_assert(std::is_same_v<expand_shape, expected_expand_shape>);
        utls::for_range_i<24>(
            [&](auto i)
            {
                assert(get<i>(x) == row_major[i]);
            });
    }

    {
        auto x = x_Expand_dims<-2, -1>(row_major);
        using test_shape = dimension_t<decltype(row_major)>;
        using expand_shape = dimension_t<decltype(x)>;
        using expected_expand_shape = shape_idx::shape<24, 1, 1>;
        static_assert(std::is_same_v<expand_shape, expected_expand_shape>);
        utls::for_range_i<24>(
            [&](auto i)
            {
                assert(get<i>(x) == row_major[i]);
            });
    }

    {
        auto x = row_major | x_Expand_dims<-2, -1>();
        using test_shape = dimension_t<decltype(row_major)>;
        using expand_shape = dimension_t<decltype(x)>;
        using expected_expand_shape = shape_idx::shape<24, 1, 1>;
        static_assert(std::is_same_v<expand_shape, expected_expand_shape>);
        utls::for_range_i<24>(
            [&](auto i)
            {
                assert(get<i>(x) == row_major[i]);
            });
    }

    {
        auto x = x_expand_dims<1, 2>(row_major);
        using test_shape = dimension_t<decltype(row_major)>;
        using expand_shape = dimension_t<decltype(x)>;
        using expected_expand_shape = shape_idx::shape<24, 1, 1>;
        static_assert(std::is_same_v<expand_shape, expected_expand_shape>);
        utls::for_range_i<24>(
            [&](auto i)
            {
                assert(get<i>(x) == row_major[i]);
            });
    }

    {
        auto t = to_tensor(row_major);
        auto x = v_expand_dims<1, 2>(t);
        set<5>(x, 9);
        assert((get<5, 0, 0>(x)) == get<5>(t));
        assert(get<5>(x) == get<5>(t));
    }

    {
        auto t = to_tensor(row_major);
        auto x = t | v_expand_dims<1, 2>();
        set<5>(x, 9);
        assert((get<5, 0, 0>(x)) == get<5>(t));
        assert(get<5>(x) == get<5>(t));
    }

    {
        auto t = to_tensor(row_major);
        auto x = v_Expand_dims<-1, -2>(t);
        set<5>(x, 9);
        assert((get<5, 0, 0>(x)) == get<5>(t));
        assert(get<5>(x) == get<5>(t));
    }

    {
        auto t = to_tensor(row_major);
        auto x = t | v_Expand_dims<-1, -2>();
        set<5>(x, 9);
        assert((get<5, 0, 0>(x)) == get<5>(t));
        assert(get<5>(x) == get<5>(t));
    }
}

void test_view_shape()
{
    test_reshape();
    test_expand_dims();
}
