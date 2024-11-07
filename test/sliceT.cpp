#include <iostream>
#include <type_traits>
#include "mpl/slice.hpp"

using namespace cpie::mpl;

void test_slice()
{
    using namespace views::shape_slc;
    using namespace type_list;

    std::cout << "}-----test_slice-----{" << std::endl;
    //------------------------------------------------------------------------------------------------------------------
    static_assert(is_default_slice_v<lrange0>);
    static_assert(is_default_slice_v<lrange0>);
    static_assert(!is_default_slice_v<alrange1<1>>);
    static_assert(!is_default_slice_v<alrange1<1>>);
    static_assert(is_signed_slice_v<alrange1<-1>>);
    static_assert(is_signed_slice_v<alrange1<1>>);
    static_assert(is_signed_slice_v<alrange2<1, -2>>);
    static_assert(is_signed_slice_v<alrange3<1, -2, 3>>);
    //------------------------------------------------------------------------------------------------------------------
    static_assert(std::is_same_v<_lranges_of_range1_from_idx<1, 2, 3>, typelist<lrange1<1>, lrange1<2>, lrange1<3>>>);
    static_assert(std::is_same_v<_lranges_of_range1_from_idx<0, 2, 3>, typelist<lrange1<0>, lrange1<2>, lrange1<3>>>);
    //------------------------------------------------------------------------------------------------------------------
    static_assert(std::is_same_v<_lranges_of_range1_from_Idx<-1, 2, 3>, typelist<alrange1<-1>, alrange1<2>, alrange1<3>>>);
    static_assert(std::is_same_v<_lranges_of_range1_from_Idx<0, -2, 3>, typelist<alrange1<0>, alrange1<-2>, alrange1<3>>>);
    static_assert(std::is_same_v<_lranges_of_range1_from_Idx<0, 2, -3>, typelist<alrange1<0>, alrange1<2>, alrange1<-3>>>);
    //------------------------------------------------------------------------------------------------------------------
    static_assert(std::is_same_v<_lranges_of_range1_from_select<shape_idx::shape<0, 2, 3>>, typelist<lrange1<0>, lrange1<2>, lrange1<3>>>);
    //------------------------------------------------------------------------------------------------------------------
    static_assert(std::is_same_v<_alranges_of_range1_from_select<shape_idx::aselect<0, -2, 3>>, typelist<alrange1<0>, alrange1<-2>, alrange1<3>>>);
    static_assert(std::is_same_v<_alranges_of_range1_from_select<shape_idx::aselect<0, -2, -3>>, typelist<alrange1<0>, alrange1<-2>, alrange1<-3>>>);
    //------------------------------------------------------------------------------------------------------------------
    static_assert(std::is_same_v<lranges_from_idx<shape_idx::shape<3, 4, 5, 6>, 1, 2>, typelist<lrange1<1>, lrange1<2>, lrange0, lrange0>>);
    static_assert(std::is_same_v<lranges_from_Idx<shape_idx::shape<3, 4, 5, 6>, 1, -2>, typelist<alrange1<1>, alrange1<-2>, lrange0, lrange0>>);
    //------------------------------------------------------------------------------------------------------------------
    static_assert(std::is_same_v<lranges_from_idx_r<shape_idx::shape<3, 4, 5, 6>, 1, 2>, typelist<lrange0, lrange0, lrange1<1>, lrange1<2>>>);
    static_assert(std::is_same_v<alranges_from_idx_r<shape_idx::shape<3, 4, 5, 6>, 1, -2>, typelist<lrange0, lrange0, alrange1<1>, alrange1<-2>>>);
    //------------------------------------------------------------------------------------------------------------------
    static_assert(std::is_same_v<lranges_from_select<shape_idx::shape<3, 4, 5, 6>, shape_idx::select<1, 2>>, typelist<lrange1<1>, lrange1<2>, lrange0, lrange0>>);
    static_assert(std::is_same_v<lranges_from_select<shape_idx::shape<3, 4, 5, 6>, shape_idx::aselect<-1, 2>>, typelist<alrange1<-1>, alrange1<2>, lrange0, lrange0>>);
    //------------------------------------------------------------------------------------------------------------------
    static_assert(std::is_same_v<lranges_from_select_r<shape_idx::shape<3, 4, 5, 6>, shape_idx::select<1, 2>>, typelist<lrange0, lrange0, lrange1<1>, lrange1<2>>>);
    static_assert(std::is_same_v<alranges_from_select_r<shape_idx::shape<3, 4, 5, 6>, shape_idx::aselect<1, -2>>, lranges<lrange0, lrange0, alrange1<1>, alrange1<-2>>>);

    // contiguous
    {
        static_assert(lrange1<3>::is_contiguous);
        static_assert(lrange2<3, 4>::is_contiguous);
        static_assert(lrange3<3, 4, 1>::is_contiguous);
        static_assert(!lrange3<3, 4, 3>::is_contiguous);

        using s0 = lranges<lrange1<3>, lrange0>;
        static_assert(is_contiguous<s0>::value);

        using s1 = lranges<lrange1<3>>;
        static_assert(is_contiguous<s1>::value);

        using s2 = lranges<lrange2<3, 5>>;
        static_assert(is_contiguous<s2>::value);

        using s3 = lranges<lrange3<3, 5, 1>>;
        static_assert(is_contiguous<s3>::value);

        using s4 = lranges<lrange3<3, 5, 3>>;
        static_assert(!is_contiguous<s4>::value);

        using s5 = lranges<lrangeN<3, 5, 3>>;
        static_assert(!is_contiguous<s5>::value);

        using s6 = lranges<lrangeN<3, 5, 3>, lrange0, lrange0>;
        static_assert(!is_contiguous<s6>::value);

        using s7 = lranges<lrange1<5>, lrange0, lrange0>;
        static_assert(is_contiguous<s7>::value);

        using s8 = lranges<lrange1<5>, lrange1<3>, lrange0>;
        static_assert(!is_contiguous<s8>::value);

        using s9 = lranges<lrange2<1, 4>, lrange1<3>, lrange0>;
        static_assert(!is_contiguous<s9>::value);

        using s10 = lranges<lrange2<1, 4>, lrange0, lrange0>;
        static_assert(is_contiguous<s10>::value);

        using s11 = lranges<lidx1<1>, lrange0, lrange0>;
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
        using _slices = lranges<alidx1<2>, lrange0, alrange3<2, 0, -1>>;
        using slices = signed2real_t<shape, _slices>;
        using result_shape = slice_shape_t<shape, slices>;
        static_assert(std::is_same_v<result_shape, shape_idx::shape<2, 2>>);
        using slice_select = shape_idx::select<1, 1>;
        using map_sel = map_slice_i_2_base_i_t<shape, slices, slice_select>;
        using test_map_sel = shape_idx::select<2, 1, 1>;
        static_assert(std::is_same_v<map_sel, test_map_sel>);
        static_assert(is_alranges_v<_slices>);
    }

    {
        using shape = shape_idx::shape<4, 2, 3>;
        using _slices = lranges<alidx1<-2>, lrange0, alrange3<2, 0, -1>>;
        using slices = signed2real_t<shape, _slices>;
        using result_shape = slice_shape_t<shape, slices>;
        static_assert(std::is_same_v<result_shape, shape_idx::shape<2, 2>>);
        using slice_select = shape_idx::select<1, 1>;
        using map_sel = map_slice_i_2_base_i_t<shape, slices, slice_select>;
        using test_map_sel = shape_idx::select<2, 1, 1>;
        static_assert(std::is_same_v<map_sel, test_map_sel>);
        static_assert(is_alranges_v<_slices>);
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
        using _slices = lranges<alrange3<2, 0, -1>, alidx1<1>, lrange0>;
        using slices = signed2real_t<shape, _slices>;
        using result_shape = slice_shape_t<shape, slices>;
        static_assert(std::is_same_v<result_shape, shape_idx::shape<2, 3>>);
        using slice_select = shape_idx::select<1, 1>;
        using map_sel = map_slice_i_2_base_i_t<shape, slices, slice_select>;
        using test_map_sel = shape_idx::select<1, 1, 1>;
        static_assert(std::is_same_v<map_sel, test_map_sel>);
        static_assert(!is_alranges_v<slices>);
    }

    // step < 0
    {
        using shape = shape_idx::shape<4, 2, 3>;
        using _slices = lranges<alrange3<-2, 0, -1>, alidx1<1>, lrange0>;
        using slices = signed2real_t<shape, _slices>;
        using result_shape = slice_shape_t<shape, slices>;
        static_assert(std::is_same_v<result_shape, shape_idx::shape<2, 3>>);
        using _slice_select = shape_idx::aselect<-1, -2>;
        using slice_select = shape_idx::asel2sel_t<shape_idx::shape<2, 3>, _slice_select>;
        using map_sel = map_slice_i_2_base_i_t<shape, slices, slice_select>;
        using test_map_sel = shape_idx::select<1, 1, 1>;
        static_assert(std::is_same_v<map_sel, test_map_sel>);
        static_assert(!is_alranges_v<slices>);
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
        using _slices = lranges<alrange3<2, 0, -1>, alidx1<1>, alrange3<2, 0, -1>>;
        using slices = signed2real_t<shape, _slices>;
        using result_shape = slice_shape_t<shape, slices>;
        static_assert(std::is_same_v<result_shape, shape_idx::shape<2, 2>>);
        using slice_select = shape_idx::select<1, 1>;
        using map_sel = map_slice_i_2_base_i_t<shape, slices, slice_select>;
        using test_map_sel = shape_idx::select<1, 1, 1>;
        static_assert(std::is_same_v<map_sel, test_map_sel>);
        static_assert(!is_alranges_v<slices>);
    }

    // step < 0
    {
        using shape = shape_idx::shape<4, 2, 3>;
        using _slices = lranges<alrange3<2, 0, -1>, alidx1<1>, alrange3<-1, 0, -1>>;
        using slices = signed2real_t<shape, _slices>;
        using result_shape = slice_shape_t<shape, slices>;
        static_assert(std::is_same_v<result_shape, shape_idx::shape<2, 2>>);
        using slice_select = shape_idx::select<1, 1>;
        using map_sel = map_slice_i_2_base_i_t<shape, slices, slice_select>;
        using test_map_sel = shape_idx::select<1, 1, 1>;
        static_assert(std::is_same_v<map_sel, test_map_sel>);
        static_assert(!is_alranges_v<slices>);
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
        using _slices = lranges<alidx1<2>, lrange0, alrange2<1, 3>>;
        using slices = signed2real_t<shape, _slices>;
        using result_shape = slice_shape_t<shape, slices>;
        static_assert(std::is_same_v<result_shape, shape_idx::shape<2, 2>>);
        using slice_select = shape_idx::select<1, 1>;
        using map_sel = map_slice_i_2_base_i_t<shape, slices, slice_select>;
        using test_map_sel = shape_idx::select<2, 1, 2>;
        static_assert(std::is_same_v<map_sel, test_map_sel>);
        static_assert(!is_alranges_v<slices>);
    }

    {
        using shape = shape_idx::shape<4, 2, 3>;
        using _slices = lranges<alidx1<2>, lrange0, alrange2<-2, 3>>;
        using slices = signed2real_t<shape, _slices>;
        using result_shape = slice_shape_t<shape, slices>;
        static_assert(std::is_same_v<result_shape, shape_idx::shape<2, 2>>);
        using slice_select = shape_idx::select<1, 1>;
        using map_sel = map_slice_i_2_base_i_t<shape, slices, slice_select>;
        using test_map_sel = shape_idx::select<2, 1, 2>;
        static_assert(std::is_same_v<map_sel, test_map_sel>);
        static_assert(!is_alranges_v<slices>);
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
        using _slices = lranges<alidx1<2>, alidx1<0>, alrange2<1, 3>>;
        using slices = signed2real_t<shape, _slices>;
        using result_shape = slice_shape_t<shape, slices>;
        static_assert(std::is_same_v<result_shape, shape_idx::shape<2>>);
        using slice_select = shape_idx::select<1>;
        using map_sel = map_slice_i_2_base_i_t<shape, slices, slice_select>;
        using test_map_sel = shape_idx::select<2, 0, 2>;
        static_assert(std::is_same_v<map_sel, test_map_sel>);
        static_assert(!is_alranges_v<slices>);
    }

    {
        using shape = shape_idx::shape<4, 2, 3>;
        using _slices = lranges<alidx1<-2>, alidx1<0>, alrange2<1, 3>>;
        using slices = signed2real_t<shape, _slices>;
        using result_shape = slice_shape_t<shape, slices>;
        static_assert(std::is_same_v<result_shape, shape_idx::shape<2>>);
        using slice_select = shape_idx::select<1>;
        using map_sel = map_slice_i_2_base_i_t<shape, slices, slice_select>;
        using test_map_sel = shape_idx::select<2, 0, 2>;
        static_assert(std::is_same_v<map_sel, test_map_sel>);
        static_assert(!is_alranges_v<slices>);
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
        using _slices = lranges<lrange0, alidx1<0>, alrange2<1, 3>>;
        using slices = signed2real_t<shape, _slices>;
        using result_shape = slice_shape_t<shape, slices>;
        static_assert(std::is_same_v<result_shape, shape_idx::shape<4, 2>>);
        using slice_select = shape_idx::select<1, 0>;
        using map_sel = map_slice_i_2_base_i_t<shape, slices, slice_select>;
        using test_map_sel = shape_idx::select<1, 0, 1>;
        static_assert(std::is_same_v<map_sel, test_map_sel>);
        static_assert(is_alranges_v<_slices>);
        static_assert(!is_alranges_v<slices>);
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
        using _slices = lranges<alidx1<2>, alidx1<0>, alidx1<1>>;
        using slices = signed2real_t<shape, _slices>;
        using result_shape = slice_shape_t<shape, slices>;
        static_assert(std::is_same_v<result_shape, idx_seq::idx_sequence<t_dimension, 1>>);
        using slice_select = shape_idx::select<0>;
        using map_sel = map_slice_i_2_base_i_t<shape, slices, slice_select>;
        using test_map_sel = shape_idx::select<2, 0, 1>;
        static_assert(std::is_same_v<map_sel, test_map_sel>);
        static_assert(!is_alranges_v<slices>);
    }

    {
        using shape = shape_idx::shape<4>;
        using signed_slice = lranges<alrange3<-1, -3, -1>>;
        using real = signed2real_t<shape, signed_slice>;
        // static_assert(std::is_same_v<real, lranges<alrange3<3, 1, -1>>>);
        static_assert(is_alranges_v<signed_slice>);
    }

    {
        using shape = shape_idx::shape<4, 2>;
        using signed_slice = lranges<alrange3<-1, -3, -1>, alrange3<0, -1, 1>>;
        using real = signed2real_t<shape, signed_slice>;
        // static_assert(std::is_same_v<real, lranges<alrange3<3, 1, -1>, alrange3<0, 1, 1>>>);
        static_assert(is_alranges_v<signed_slice>);
    }

    {
        using shape = shape_idx::shape<4, 2, 3>;
        using signed_slice = lranges<alrange3<-1, -3, -1>, alrange3<0, -1, 1>, alrange3<-3, -1, 1>>;
        using real = signed2real_t<shape, signed_slice>;
        // static_assert(std::is_same_v<real, lranges<alrange3<3, 1, -1>, alrange3<0, 1, 1>, alrange3<0, 2, 1>>>);
        static_assert(is_alranges_v<signed_slice>);
    }

    {
        using shape = shape_idx::shape<4, 2, 3>;
        using signed_slice = lranges<alrange3<-1, -3, -1>, alrange2<0, -1>, alrange3<-3, -1, 1>>;
        using real = signed2real_t<shape, signed_slice>;
        // static_assert(std::is_same_v<real, lranges<alrange3<3, 1, -1>, alrange3<0, 1, 1>, alrange3<0, 2, 1>>>);
        static_assert(is_alranges_v<signed_slice>);
    }

    {
        using shape = shape_idx::shape<4, 2, 3>;
        using signed_slice = lranges<alidx1<-2>, alrange2<0, -1>, alrange3<-3, -1, 1>>;
        using real = signed2real_t<shape, signed_slice>;
        // static_assert(std::is_same_v<real, lranges<alidx1<2>, alrange3<0, 1, 1>, alrange3<0, 2, 1>>>);
        static_assert(is_alranges_v<signed_slice>);
    }
}