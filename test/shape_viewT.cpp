#include "shape_viewT.hpp"
#include <cassert>
#include "mpl/tensor.hpp"
#include "mpl/views.hpp"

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
    using shape243 = shape_idx::shape<2, 4, 3>;
    T423 t(row_major);
    // views::shape_view<T423, shape243> t243(t);
    auto t243 = reshape<shape243>(t);
    auto ct243 = creshape<shape243>(t);
    assert(get<6>(t) == get<6>(t243));
    assert(get<6>(t) == get<6>(ct243));
    assert((get<shape_idx::map_linear_2_select_t<dimension_t<T423>,6>>(t) == get<shape_idx::map_linear_2_select_t<shape243,6>>(t243)));

    {
        using namespace cpie::mpl::views::shape_slc;
        using testShape = shape_idx::shape<4, 2, 3>;
        using s0 = lrange1<0>;
        using s1 = lrangeN<0, 3, 2, 1>;
        using slices = lranges<s0, s1, lrange0>;
        
        auto reshape_view_slice =  slice<slices>(t243);
        auto creshape_view_slice =  cslice<slices>(t243);

        repr(t);
        repr(t243);
        repr(reshape_view_slice);
        repr(creshape_view_slice);
    }

}
