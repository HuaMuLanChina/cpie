#include <iostream>
#include <type_traits>
#include "mpl/core/slice.hpp"

using namespace cpie;

void test_slice()
{
    using namespace views::shape_slc;
    using namespace type_list;

    std::cout << "}-----test_slice-----{" << std::endl;
    //------------------------------------------------------------------------------------------------------------------
    static_assert(is_default_slice_v<_lrange0>);
    static_assert(is_default_slice_v<_lrange0>);
    static_assert(!is_default_slice_v<lrange1<1>>);
    static_assert(!is_default_slice_v<lrange1<1>>);
    static_assert(is_signed_slice_v<lrange1<-1>>);
    static_assert(is_signed_slice_v<lrange1<1>>);
    static_assert(is_signed_slice_v<lrange2<1, -2>>);
    static_assert(is_signed_slice_v<lrange3<1, -2, 3>>);
    //------------------------------------------------------------------------------------------------------------------
    // static_assert(std::is_same_v<_lranges_of_range1_from_idx<1, 2, 3>, typelist<_lrange1<1>, _lrange1<2>, _lrange1<3>>>);
    // static_assert(std::is_same_v<_lranges_of_range1_from_idx<0, 2, 3>, typelist<_lrange1<0>, _lrange1<2>, _lrange1<3>>>);
    //------------------------------------------------------------------------------------------------------------------
    // static_assert(std::is_same_v<lranges_of_range1_from_idx<-1, 2, 3>, typelist<lrange1<-1>, lrange1<2>, lrange1<3>>>);
    // static_assert(std::is_same_v<lranges_of_range1_from_idx<0, -2, 3>, typelist<lrange1<0>, lrange1<-2>, lrange1<3>>>);
    // static_assert(std::is_same_v<lranges_of_range1_from_idx<0, 2, -3>, typelist<lrange1<0>, lrange1<2>, lrange1<-3>>>);
    //------------------------------------------------------------------------------------------------------------------
    // static_assert(std::is_same_v<_lranges_of_range1_from_select<shape_idx::shape<0, 2, 3>>, typelist<_lrange1<0>, _lrange1<2>, _lrange1<3>>>);
    //------------------------------------------------------------------------------------------------------------------
    // static_assert(std::is_same_v<lranges_of_range1_from_select<shape_idx::aselect<0, -2, 3>>, typelist<lrange1<0>, lrange1<-2>, lrange1<3>>>);
    // static_assert(std::is_same_v<lranges_of_range1_from_select<shape_idx::aselect<0, -2, -3>>, typelist<lrange1<0>, lrange1<-2>, lrange1<-3>>>);
    //------------------------------------------------------------------------------------------------------------------
    static_assert(std::is_same_v<_lranges_from_idx<shape_idx::shape<3, 4, 5, 6>, 1, 2>, typelist<_lrange1<1>, _lrange1<2>, _lrange0, _lrange0>>);
    static_assert(std::is_same_v<lranges_from_idx<shape_idx::shape<3, 4, 5, 6>, 1, -2>, typelist<lrange1<1>, lrange1<-2>, _lrange0, _lrange0>>);
    //------------------------------------------------------------------------------------------------------------------
    static_assert(std::is_same_v<_lranges_from_idx_r<shape_idx::shape<3, 4, 5, 6>, 1, 2>, typelist<_lrange0, _lrange0, _lrange1<1>, _lrange1<2>>>);
    static_assert(std::is_same_v<lranges_from_idx_r<shape_idx::shape<3, 4, 5, 6>, 1, -2>, typelist<_lrange0, _lrange0, lrange1<1>, lrange1<-2>>>);
    //------------------------------------------------------------------------------------------------------------------
    static_assert(std::is_same_v<lranges_from_select<shape_idx::shape<3, 4, 5, 6>, shape_idx::select<1, 2>>, typelist<_lrange1<1>, _lrange1<2>, _lrange0, _lrange0>>);
    static_assert(std::is_same_v<lranges_from_select<shape_idx::shape<3, 4, 5, 6>, shape_idx::aselect<-1, 2>>, typelist<lrange1<-1>, lrange1<2>, _lrange0, _lrange0>>);
    //------------------------------------------------------------------------------------------------------------------
    static_assert(std::is_same_v<_lranges_from_select_r<shape_idx::shape<3, 4, 5, 6>, shape_idx::select<1, 2>>, typelist<_lrange0, _lrange0, _lrange1<1>, _lrange1<2>>>);
    static_assert(std::is_same_v<lranges_from_select_r<shape_idx::shape<3, 4, 5, 6>, shape_idx::aselect<1, -2>>, _lranges<_lrange0, _lrange0, lrange1<1>, lrange1<-2>>>);

    // contiguous
    {
        static_assert(_lrange1<3>::is_contiguous);
        static_assert(_lrange2<3, 4>::is_contiguous);
        static_assert(_lrange3<3, 4, 1>::is_contiguous);
        static_assert(!_lrange3<3, 4, 3>::is_contiguous);

        using s0 = _lranges<_lrange1<3>, _lrange0>;
        static_assert(is_contiguous<s0>::value);

        using s1 = _lranges<_lrange1<3>>;
        static_assert(is_contiguous<s1>::value);

        using s2 = _lranges<_lrange2<3, 5>>;
        static_assert(is_contiguous<s2>::value);

        using s3 = _lranges<_lrange3<3, 5, 1>>;
        static_assert(is_contiguous<s3>::value);

        using s4 = _lranges<_lrange3<3, 5, 3>>;
        static_assert(!is_contiguous<s4>::value);

        using s5 = _lranges<_lrangeN<3, 5, 3>>;
        static_assert(!is_contiguous<s5>::value);

        using s6 = _lranges<_lrangeN<3, 5, 3>, _lrange0, _lrange0>;
        static_assert(!is_contiguous<s6>::value);

        using s7 = _lranges<_lrange1<5>, _lrange0, _lrange0>;
        static_assert(is_contiguous<s7>::value);

        using s8 = _lranges<_lrange1<5>, _lrange1<3>, _lrange0>;
        static_assert(!is_contiguous<s8>::value);

        using s9 = _lranges<_lrange2<1, 4>, _lrange1<3>, _lrange0>;
        static_assert(!is_contiguous<s9>::value);

        using s10 = _lranges<_lrange2<1, 4>, _lrange0, _lrange0>;
        static_assert(is_contiguous<s10>::value);

        using s11 = _lranges<_lidx1<1>, _lrange0, _lrange0>;
        static_assert(is_contiguous<s11>::value);
    }

    // step < 0
    {
        /*(4,2,3)  slices  (1,1)
            +++     +++
            +++     +++

            +++     +++
            +++     +++

            +++     +--     +--
            +++     +--     +!-   ! is at (2,1,1)

            +++     +++
            +++     +++
        */
        using shape = shape_idx::shape<4, 2, 3>;
        using _slices = _lranges<lidx1<2>, _lrange0, lrange3<2, 0, -1>>;
        using slices = signed2real_t<shape, _slices>;
        using result_shape = slice_shape_t<shape, slices>;
        static_assert(std::is_same_v<result_shape, shape_idx::shape<2, 2>>);
        using slice_select = shape_idx::select<1, 1>;
        using map_sel = map_slice_i_2_base_i_t<shape, slices, slice_select>;
        using test_map_sel = shape_idx::select<2, 1, 1>;
        static_assert(std::is_same_v<map_sel, test_map_sel>);
        static_assert(is_lranges_v<_slices>);
    }

    {
        using shape = shape_idx::shape<4, 2, 3>;
        using _slices = _lranges<lidx1<-2>, _lrange0, lrange3<2, 0, -1>>;
        using slices = signed2real_t<shape, _slices>;
        using result_shape = slice_shape_t<shape, slices>;
        static_assert(std::is_same_v<result_shape, shape_idx::shape<2, 2>>);
        using slice_select = shape_idx::select<1, 1>;
        using map_sel = map_slice_i_2_base_i_t<shape, slices, slice_select>;
        using test_map_sel = shape_idx::select<2, 1, 1>;
        static_assert(std::is_same_v<map_sel, test_map_sel>);
        static_assert(is_lranges_v<_slices>);
    }

    // step < 0
    {
        /*(4,2,3)  slices  (1,1)
            +++     +++
            +++     +++

            +++     +++
            +++     ---     -!-

            +++     +++
            +++     ---           ! is at (1,1,1)

            +++     +++
            +++     +++
        */
        using shape = shape_idx::shape<4, 2, 3>;
        using _slices = _lranges<lrange3<2, 0, -1>, lidx1<1>, _lrange0>;
        using slices = signed2real_t<shape, _slices>;
        using result_shape = slice_shape_t<shape, slices>;
        static_assert(std::is_same_v<result_shape, shape_idx::shape<2, 3>>);
        using slice_select = shape_idx::select<1, 1>;
        using map_sel = map_slice_i_2_base_i_t<shape, slices, slice_select>;
        using test_map_sel = shape_idx::select<1, 1, 1>;
        static_assert(std::is_same_v<map_sel, test_map_sel>);
        static_assert(!is_lranges_v<slices>);
    }

    // step < 0
    {
        using shape = shape_idx::shape<4, 2, 3>;
        using _slices = _lranges<lrange3<-2, 0, -1>, lidx1<1>, _lrange0>;
        using slices = signed2real_t<shape, _slices>;
        using result_shape = slice_shape_t<shape, slices>;
        static_assert(std::is_same_v<result_shape, shape_idx::shape<2, 3>>);
        using _slice_select = shape_idx::aselect<-1, -2>;
        using slice_select = shape_idx::normalize_selection_t<shape_idx::shape<2, 3>, _slice_select>;
        using map_sel = map_slice_i_2_base_i_t<shape, slices, slice_select>;
        using test_map_sel = shape_idx::select<1, 1, 1>;
        static_assert(std::is_same_v<map_sel, test_map_sel>);
        static_assert(!is_lranges_v<slices>);
    }

    // step < 0
    {
        /*(4,2,3)  slices  (1,1)
            +++     +++
            +++     +++

            +++     +++
            +++     +--     -!-

            +++     +++
            +++     +--           ! is at (1,1,1)

            +++     +++
            +++     +++
        */
        using shape = shape_idx::shape<4, 2, 3>;
        using _slices = _lranges<lrange3<2, 0, -1>, lidx1<1>, lrange3<2, 0, -1>>;
        using slices = signed2real_t<shape, _slices>;
        using result_shape = slice_shape_t<shape, slices>;
        static_assert(std::is_same_v<result_shape, shape_idx::shape<2, 2>>);
        using slice_select = shape_idx::select<1, 1>;
        using map_sel = map_slice_i_2_base_i_t<shape, slices, slice_select>;
        using test_map_sel = shape_idx::select<1, 1, 1>;
        static_assert(std::is_same_v<map_sel, test_map_sel>);
        static_assert(!is_lranges_v<slices>);
    }

    // step < 0
    {
        using shape = shape_idx::shape<4, 2, 3>;
        using _slices = _lranges<lrange3<2, 0, -1>, lidx1<1>, lrange3<-1, 0, -1>>;
        using slices = signed2real_t<shape, _slices>;
        using result_shape = slice_shape_t<shape, slices>;
        static_assert(std::is_same_v<result_shape, shape_idx::shape<2, 2>>);
        using slice_select = shape_idx::select<1, 1>;
        using map_sel = map_slice_i_2_base_i_t<shape, slices, slice_select>;
        using test_map_sel = shape_idx::select<1, 1, 1>;
        static_assert(std::is_same_v<map_sel, test_map_sel>);
        static_assert(!is_lranges_v<slices>);
    }

    {
        /*(4,2,3)  slices  (1,1)
            +++     +++
            +++     +++

            +++     +++
            +++     +++

            +++     +--     +--
            +++     +--     +-!   ! is at (2,1,2)

            +++     +++
            +++     +++
        */
        using shape = shape_idx::shape<4, 2, 3>;
        using _slices = _lranges<lidx1<2>, _lrange0, lrange2<1, 3>>;
        using slices = signed2real_t<shape, _slices>;
        using result_shape = slice_shape_t<shape, slices>;
        static_assert(std::is_same_v<result_shape, shape_idx::shape<2, 2>>);
        using slice_select = shape_idx::select<1, 1>;
        using map_sel = map_slice_i_2_base_i_t<shape, slices, slice_select>;
        using test_map_sel = shape_idx::select<2, 1, 2>;
        static_assert(std::is_same_v<map_sel, test_map_sel>);
        static_assert(!is_lranges_v<slices>);
    }

    {
        using shape = shape_idx::shape<4, 2, 3>;
        using _slices = _lranges<lidx1<2>, _lrange0, lrange2<-2, 3>>;
        using slices = signed2real_t<shape, _slices>;
        using result_shape = slice_shape_t<shape, slices>;
        static_assert(std::is_same_v<result_shape, shape_idx::shape<2, 2>>);
        using slice_select = shape_idx::select<1, 1>;
        using map_sel = map_slice_i_2_base_i_t<shape, slices, slice_select>;
        using test_map_sel = shape_idx::select<2, 1, 2>;
        static_assert(std::is_same_v<map_sel, test_map_sel>);
        static_assert(!is_lranges_v<slices>);
    }

    {
        /* (4,2,3)  slices  (1)
            +++     +++
            +++     +++

            +++     +++
            +++     +++

            +++     +--     +-!
            +++     +++             ! is at (2,0,2)

            +++     +++
            +++     +++
        */

        using shape = shape_idx::shape<4, 2, 3>;
        using _slices = _lranges<lidx1<2>, lidx1<0>, lrange2<1, 3>>;
        using slices = signed2real_t<shape, _slices>;
        using result_shape = slice_shape_t<shape, slices>;
        static_assert(std::is_same_v<result_shape, shape_idx::shape<2>>);
        using slice_select = shape_idx::select<1>;
        using map_sel = map_slice_i_2_base_i_t<shape, slices, slice_select>;
        using test_map_sel = shape_idx::select<2, 0, 2>;
        static_assert(std::is_same_v<map_sel, test_map_sel>);
        static_assert(!is_lranges_v<slices>);
    }

    {
        using shape = shape_idx::shape<4, 2, 3>;
        using _slices = _lranges<lidx1<-2>, lidx1<0>, lrange2<1, 3>>;
        using slices = signed2real_t<shape, _slices>;
        using result_shape = slice_shape_t<shape, slices>;
        static_assert(std::is_same_v<result_shape, shape_idx::shape<2>>);
        using slice_select = shape_idx::select<1>;
        using map_sel = map_slice_i_2_base_i_t<shape, slices, slice_select>;
        using test_map_sel = shape_idx::select<2, 0, 2>;
        static_assert(std::is_same_v<map_sel, test_map_sel>);
        static_assert(!is_lranges_v<slices>);
    }

    {
        /* (4,2,3)  slices  (1,0)
            +++     +--
            +++     +++

            +++     +--     +!-
            +++     +++

            +++     +--
            +++     +++             ! is at (1,0,1)

            +++     +--
            +++     +++
        */
        using shape = shape_idx::shape<4, 2, 3>;
        using _slices = _lranges<_lrange0, lidx1<0>, lrange2<1, 3>>;
        using slices = signed2real_t<shape, _slices>;
        using result_shape = slice_shape_t<shape, slices>;
        static_assert(std::is_same_v<result_shape, shape_idx::shape<4, 2>>);
        using slice_select = shape_idx::select<1, 0>;
        using map_sel = map_slice_i_2_base_i_t<shape, slices, slice_select>;
        using test_map_sel = shape_idx::select<1, 0, 1>;
        static_assert(std::is_same_v<map_sel, test_map_sel>);
        static_assert(is_lranges_v<_slices>);
        static_assert(!is_lranges_v<slices>);
    }

    {
        /* (4,2,3)  slices  (0)
            +++     +++
            +++     +++

            +++     +++
            +++     +++

            +++     +-+     +!+
            +++     +++             ! is at (2,0,1)

            +++     +++
            +++     +++
        */

        using shape = shape_idx::shape<4, 2, 3>;
        using _slices = _lranges<lidx1<2>, lidx1<0>, lidx1<1>>;
        using slices = signed2real_t<shape, _slices>;
        using result_shape = slice_shape_t<shape, slices>;
        static_assert(std::is_same_v<result_shape, idx_seq::idx_sequence<t_dimension, 1>>);
        using slice_select = shape_idx::select<0>;
        using map_sel = map_slice_i_2_base_i_t<shape, slices, slice_select>;
        using test_map_sel = shape_idx::select<2, 0, 1>;
        static_assert(std::is_same_v<map_sel, test_map_sel>);
        static_assert(!is_lranges_v<slices>);
    }

    {
        using shape = shape_idx::shape<4>;
        using signed_slice = _lranges<lrange3<-1, -3, -1>>;
        using real = signed2real_t<shape, signed_slice>;
        // static_assert(std::is_same_v<real, _lranges<lrange3<3, 1, -1>>>);
        static_assert(is_lranges_v<signed_slice>);
    }

    {
        using shape = shape_idx::shape<4, 2>;
        using signed_slice = _lranges<lrange3<-1, -3, -1>, lrange3<0, -1, 1>>;
        using real = signed2real_t<shape, signed_slice>;
        // static_assert(std::is_same_v<real, _lranges<lrange3<3, 1, -1>, lrange3<0, 1, 1>>>);
        static_assert(is_lranges_v<signed_slice>);
    }

    {
        using shape = shape_idx::shape<4, 2, 3>;
        using signed_slice = _lranges<lrange3<-1, -3, -1>, lrange3<0, -1, 1>, lrange3<-3, -1, 1>>;
        using real = signed2real_t<shape, signed_slice>;
        // static_assert(std::is_same_v<real, _lranges<lrange3<3, 1, -1>, lrange3<0, 1, 1>, lrange3<0, 2, 1>>>);
        static_assert(is_lranges_v<signed_slice>);
    }

    {
        using shape = shape_idx::shape<4, 2, 3>;
        using signed_slice = _lranges<lrange3<-1, -3, -1>, lrange2<0, -1>, lrange3<-3, -1, 1>>;
        using real = signed2real_t<shape, signed_slice>;
        // static_assert(std::is_same_v<real, _lranges<lrange3<3, 1, -1>, lrange3<0, 1, 1>, lrange3<0, 2, 1>>>);
        static_assert(is_lranges_v<signed_slice>);
    }

    {
        using shape = shape_idx::shape<4, 2, 3>;
        using signed_slice = _lranges<lidx1<-2>, lrange2<0, -1>, lrange3<-3, -1, 1>>;
        using real = signed2real_t<shape, signed_slice>;
        // static_assert(std::is_same_v<real, _lranges<lidx1<2>, lrange3<0, 1, 1>, lrange3<0, 2, 1>>>);
        static_assert(is_lranges_v<signed_slice>);
    }
}