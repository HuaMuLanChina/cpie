#include "view_shape_viewT.hpp"
#include <cassert>
#include "mpl/tensor.hpp"

using namespace cpie::mpl;

namespace shape_viewT_test_data
{
    // static only-in-this-file data for testing
    static const float row_major[24] = {0, 1, 2, 3, 10, 11, 12, 13, 20, 21, 22, 23, 100, 101, 102, 103, 110, 111, 112, 113, 120, 121, 122, 123};

    using T423 = tensor<float, shape_idx::shape<4, 2, 3>>;

} // namespace tensorT_test_data

void test_shape_view()
{
    using namespace shape_viewT_test_data;
    using namespace cpie::mpl::views::shape_slc;
    using shape243 = shape_idx::shape<2, 4, 3>;
    T423 t(row_major);
    // views::shape_view<T423, shape243> t243(t);
    auto t243 = v_reshape<shape243>(t);
    auto ct243 = cv_reshape<shape243>(t);
    assert(get<6>(t) == get<6>(t243));
    assert(get<6>(t) == get<6>(ct243));
    assert((get<shape_idx::map_linear_2_select_t<dimension_t<T423>, 6>>(t) == get<shape_idx::map_linear_2_select_t<shape243, 6>>(t243)));

    // v_slice after v_reshape
    {
        using s0 = lrange1<0>;
        using s1 = lrangeN<0, 3, 2, 1>;
        using slices = lranges<s0, s1, lrange0>;

        auto reshape_view_slice = v_slice<slices>(t243);
        auto creshape_view_slice = cv_slice<slices>(t243);

        repr(t);
        repr(t243);
        repr(reshape_view_slice);
        repr(creshape_view_slice);

        static_assert(!is_contiguous_v<decltype(reshape_view_slice)>);
        static_assert(is_view_v<decltype(reshape_view_slice)>);
        static_assert(!is_const_v<decltype(reshape_view_slice)>);
        static_assert(is_const_v<decltype(creshape_view_slice)>);
    }
    // contiguous v_slice after v_reshape
    {
        using s0 = lrange1<0>;
        using slices = lranges<s0, lrange0, lrange0>;

        auto reshape_view_slice = v_slice<slices>(t243);
        auto creshape_view_slice = cv_slice<slices>(t243);

        static_assert(is_contiguous_v<decltype(reshape_view_slice)>);
        static_assert(is_view_v<decltype(reshape_view_slice)>);
        static_assert(!is_const_v<decltype(reshape_view_slice)>);
        static_assert(is_const_v<decltype(creshape_view_slice)>);
    }
    // v_reshape after v_slice after v_reshape
    {
        using s0 = lrange1<0>;
        using slices = lranges<s0, lrange0, lrange0>;

        auto reshape_view_slice = v_slice<slices>(t243); // shape<1,4,3>
        auto creshape_view_slice = cv_slice<slices>(t243);

        auto r_c_r223 = v_reshape<shape_idx::shape<2, 2, 3>>(reshape_view_slice);

        std::cout << type_name<decltype(r_c_r223)> << std::endl;

        static_assert(is_contiguous_v<decltype(r_c_r223)>);
        static_assert(is_view_v<decltype(r_c_r223)>);
        static_assert(!is_const_v<decltype(r_c_r223)>);
    }
    // array v_reshape v_slice
    {
        float arr[2][3][4] = {0, 1, 2, 3, 10, 11, 12, 13, 20, 21, 22, 23, 100, 101, 102, 103, 110, 111, 112, 113, 120, 121, 122, 123};
        auto r423 = v_reshape<shape_idx::shape<4,2,3>>(arr);
        repr(r423);
        using s0 = lrange1<0>;
        using slices = lranges<s0, lrange0, lrange0>;
        auto sl = v_slice<slices>(r423);
        repr(sl);
        static_assert(is_contiguous_v<decltype(sl)>);
        static_assert(is_view_v<decltype(sl)>);
        static_assert(!is_const_v<decltype(sl)>);
        auto r32 = v_reshape<shape_idx::shape<3,2>>(sl);
        repr(r32);
        static_assert(is_contiguous_v<decltype(r32)>);
        static_assert(is_view_v<decltype(r32)>);
        static_assert(!is_const_v<decltype(r32)>);
            static_assert(!is_expression_v<decltype(r32)>);
        auto s2 = v_slice<lranges<lrange1<1>,lrange0>>(r32);
        repr(s2);
    }
}
