#include <iostream>
#include <cassert>

#include "view_sliceT.hpp"
#include "mpl/slice.hpp"
#include "mpl/tensor.hpp"
// #include "mpl/tensor/tensor.hpp"
// #include "mpl/tensor/views/shape_view.hpp"
// #include "mpl/tensor/views/slice_view.hpp"
#include "mpl/algorithm/element_wise.hpp"
#include "mpl/algorithm/broadcasting.hpp"
#include "mpl/math.hpp"
#include "mpl/functional.hpp"
#include "mpl/utls/for_range_i.hpp"

using namespace cpie::mpl;

namespace sliceT_test_data
{
    // static only-in-this-file data for testing
    static const float row_major[24] = {0, 1, 2, 3, 10, 11, 12, 13, 20, 21, 22, 23, 100, 101, 102, 103, 110, 111, 112, 113, 120, 121, 122, 123};
    static const float one_24[24] = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};

    static const int i0 = 0, i1 = 1, i2 = 2, i3 = 3, i4 = 4, i5 = 5;
    static const float da0[6] = {i0, i1, i2, i3, i4, i5};
    static const float da1[6] = {i0 * 2, i1 * 2, i2 * 2, i3 * 2, i4 * 2, i5 * 2};
    static const float add[6] = {i0 * 3, i1 * 3, i2 * 3, i3 * 3, i4 * 3, i5 * 3};
    static const float sub[6] = {-i0, -i1, -i2, -i3, -i4, -i5};
    static const float div[6] = {0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f};
    static const float vv0[3] = {i0, i1, i2};

    using T423 = tensor<float, shape_idx::shape<4, 2, 3>>;
    using T213 = tensor<float, shape_idx::shape<2, 1, 3>>;
    using T3 = tensor<float, shape_idx::shape<3>>;
    using T1 = tensor<float, shape_idx::shape<1>>;
    using TD1 = tensor<double, shape_idx::shape<1>>;

} // namespace tensorT_test_data

static void test_static()
{
    using namespace views::shape_slc;
    using namespace type_list;

    static_assert(std::is_same_v<_lranges_of_range1_from_idx<1, 2, 3>, typelist<lrange1<1>, lrange1<2>, lrange1<3>>>);
    static_assert(std::is_same_v<_lranges_of_range1_from_idx<0, 2, 3>, typelist<lrange1<0>, lrange1<2>, lrange1<3>>>);
    static_assert(std::is_same_v<_lranges_of_range1_from_select<shape_idx::shape<0, 2, 3>>, typelist<lrange1<0>, lrange1<2>, lrange1<3>>>);
    static_assert(std::is_same_v<lranges_from_idx<shape_idx::shape<3, 4, 5, 6>, 1, 2>, typelist<lrange1<1>, lrange1<2>, lrange0, lrange0>>);
    static_assert(std::is_same_v<lranges_from_idx_r<shape_idx::shape<3, 4, 5, 6>, 1, 2>, typelist<lrange0, lrange0, lrange1<1>, lrange1<2>>>);
    static_assert(std::is_same_v<lranges_from_select<shape_idx::shape<3, 4, 5, 6>, shape_idx::select<1, 2>>, typelist<lrange1<1>, lrange1<2>, lrange0, lrange0>>);
    static_assert(std::is_same_v<lranges_from_select_r<shape_idx::shape<3, 4, 5, 6>, shape_idx::select<1, 2>>, typelist<lrange0, lrange0, lrange1<1>, lrange1<2>>>);
}

void test_view_slice()
{
    using namespace sliceT_test_data;
    using namespace views;

    // contiguous
    {
        using namespace shape_slc;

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

    //step < 0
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
        using namespace shape_slc;
        using shape = shape_idx::shape<4, 2, 3>;
        using slices = lranges<lidx1<2>, lrange0, lrange3<2, 0, -1>>;
        using result_shape = slice_shape_t<shape, slices>;
        static_assert(std::is_same_v<result_shape, shape_idx::shape<2, 2>>);
        using slice_select = shape_idx::select<1, 1>;
        using map_sel = map_slice_i_2_base_i_t<shape, slices, slice_select>;
        using test_map_sel = shape_idx::select<2, 1, 1>;
        static_assert(std::is_same_v<map_sel, test_map_sel>);
    }

    //step < 0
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
        using namespace shape_slc;
        using shape = shape_idx::shape<4, 2, 3>;
        using slices = lranges<lrange3<2, 0, -1>, lidx1<1>, lrange0>;
        using result_shape = slice_shape_t<shape, slices>;
        static_assert(std::is_same_v<result_shape, shape_idx::shape<2, 3>>);
        using slice_select = shape_idx::select<1, 1>;
        using map_sel = map_slice_i_2_base_i_t<shape, slices, slice_select>;
        using test_map_sel = shape_idx::select<1, 1, 1>;
        static_assert(std::is_same_v<map_sel, test_map_sel>);
    }

    //step < 0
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
        using namespace shape_slc;
        using shape = shape_idx::shape<4, 2, 3>;
        using slices = lranges<lrange3<2, 0, -1>, lidx1<1>, lrange3<2, 0, -1>>;
        using result_shape = slice_shape_t<shape, slices>;
        static_assert(std::is_same_v<result_shape, shape_idx::shape<2, 2>>);
        using slice_select = shape_idx::select<1, 1>;
        using map_sel = map_slice_i_2_base_i_t<shape, slices, slice_select>;
        using test_map_sel = shape_idx::select<1, 1, 1>;
        static_assert(std::is_same_v<map_sel, test_map_sel>);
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
        using namespace shape_slc;
        using shape = shape_idx::shape<4, 2, 3>;
        using slices = lranges<lidx1<2>, lrange0, lrange2<1, 3>>;
        using result_shape = slice_shape_t<shape, slices>;
        static_assert(std::is_same_v<result_shape, shape_idx::shape<2, 2>>);
        using slice_select = shape_idx::select<1, 1>;
        using map_sel = map_slice_i_2_base_i_t<shape, slices, slice_select>;
        using test_map_sel = shape_idx::select<2, 1, 2>;
        static_assert(std::is_same_v<map_sel, test_map_sel>);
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

        using namespace shape_slc;
        using shape = shape_idx::shape<4, 2, 3>;
        using slices = lranges<lidx1<2>, lidx1<0>, lrange2<1, 3>>;
        using result_shape = slice_shape_t<shape, slices>;
        static_assert(std::is_same_v<result_shape, shape_idx::shape<2>>);
        using slice_select = shape_idx::select<1>;
        using map_sel = map_slice_i_2_base_i_t<shape, slices, slice_select>;
        using test_map_sel = shape_idx::select<2, 0, 2>;
        static_assert(std::is_same_v<map_sel, test_map_sel>);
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
        using namespace shape_slc;
        using shape = shape_idx::shape<4, 2, 3>;
        using slices = lranges<lrange0, lidx1<0>, lrange2<1, 3>>;
        using result_shape = slice_shape_t<shape, slices>;
        static_assert(std::is_same_v<result_shape, shape_idx::shape<4, 2>>);
        using slice_select = shape_idx::select<1, 0>;
        using map_sel = map_slice_i_2_base_i_t<shape, slices, slice_select>;
        using test_map_sel = shape_idx::select<1, 0, 1>;
        static_assert(std::is_same_v<map_sel, test_map_sel>);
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

        using namespace shape_slc;
        using shape = shape_idx::shape<4, 2, 3>;
        using slices = lranges<lidx1<2>, lidx1<0>, lidx1<1>>;
        using result_shape = slice_shape_t<shape, slices>;
        static_assert(std::is_same_v<result_shape, idx_seq::idx_sequence<t_dimension, 1>>);
        using slice_select = shape_idx::select<0>;
        using map_sel = map_slice_i_2_base_i_t<shape, slices, slice_select>;
        using test_map_sel = shape_idx::select<2, 0, 1>;
        static_assert(std::is_same_v<map_sel, test_map_sel>);
    }
    // v_slice view
    {
        using testShape = shape_idx::shape<4, 2, 3>;
        using slc131 = shape_slc::lrange2<1, 3>;
        using slc123 = shape_slc::lrange3<1, 2, 3>;
        using slc0221 = shape_slc::lrangeN<0, 2, 2, 1>;
        const t_dimension ss0 = slc131::size();

        using slices = shape_slc::lranges<slc131, slc123, slc0221>;
        // shape_slc::details::slice_shapeT<testShape, slices>::type;
        // shape_slc::slice_shape_t<testShape, slices>;
        using slectI = shape_idx::shape<1, 0, 2>;
        // Tshape = <4,2,3> Tslices = <1,3,1>,<1,2,3>,[0,2,2,1] to slice_shape_t<slices>::type=shape<2,1,4> with Tselect = <1,0,2>  select Tshape with <2,1,2>
        //[0,1,2,3]               [0,1]                 [0,1,2]         Tshape   shape range [0,4) [0,2) [0,3)
        //  [1,2]=v_slice<1,3,1>      [1]=v_slice<1,2,3>  as[0,2,2,1]       sliced range
        //     1                     0                       2          Tselect = <1,0,2>
        //     *=2                   *=1                     *=2
        // shape_slc::details::map_shape_2_sliceT<testShape, slices, slectI>::_Off;
        // shape_slc::details::map_shape_2_sliceT<testShape, slices, slectI>::_nextshape::value_type;
        // shape_slc::details::map_shape_2_sliceT<testShape, slices, slectI>::_nextslice;
        // shape_slc::details::map_shape_2_sliceT<testShape, slices, slectI>::_nextselect::value_type;
        const t_dimension si00 = testShape::size();
        // shape_slc::details::map_shape_2_sliceT<testShape, slices, slectI>::type::value_type;
        using mapI = shape_slc::map_slice_i_2_base_i_t<testShape, slices, slectI>;
        T423 s423(row_major);

        slice_view<T423, slices> sview(s423);
        float sv102 = get<slectI>(sview);
        float s212 = get<mapI>(s423);
        // std::cout << sv102 << ":" << s212 << std::endl;
        assert((get<slectI>(sview)) == (get<mapI>(s423)));

        auto to_v = v_slice<slices>(s423);
        assert((get<slectI>(to_v)) == (get<mapI>(s423)));
    }
    // v_slice view use lrange0/default_slice
    {
        T423 s423(row_major);
        using testShape = shape_idx::shape<4, 2, 3>;
        using slc131 = shape_slc::lrange2<1, 3>;
        using slc0221 = shape_slc::lrangeN<0, 2, 2, 1>;
        using slices = shape_slc::lranges<slc131, shape_slc::lrange0, slc0221>;

        static_assert(shape_idx::equal_v<shape_slc::slice_shape_t<testShape, slices>, shape_idx::shape<2, 2, 4>>);
        slice_view<T423, slices> sview(s423);

        {
            using slectI = shape_idx::shape<1, 0, 2>;
            using mapI = shape_slc::map_slice_i_2_base_i_t<testShape, slices, slectI>;
            assert((get<slectI>(sview)) == (get<mapI>(s423)));
            auto to_v = v_slice<slices>(s423);
            static_assert(!is_expression_v<decltype(to_v)>);
            assert((get<slectI>(to_v)) == (get<mapI>(s423)));
        }

        {
            using slectI = shape_idx::shape<1, 1, 2>;
            using mapI = shape_slc::map_slice_i_2_base_i_t<testShape, slices, slectI>;
            assert((get<slectI>(sview)) == (get<mapI>(s423)));
            auto to_v = v_slice<slices>(s423);
            assert((get<slectI>(to_v)) == (get<mapI>(s423)));
        }

        {
            using slectI = shape_idx::shape<0, 0, 0>;
            using mapI = shape_slc::map_slice_i_2_base_i_t<testShape, slices, slectI>;
            assert((get<slectI>(sview)) == (get<mapI>(s423)));
            auto to_v = v_slice<slices>(s423);
            assert((get<slectI>(to_v)) == (get<mapI>(s423)));
        }
    }
    // v_slice v_slice view
    {

        T423 s423(row_major);
        using testShape = shape_idx::shape<4, 2, 3>;
        using slc131 = shape_slc::lrange2<1, 3>;
        using slc0221 = shape_slc::lrangeN<0, 2, 2, 1>;
        using slices = shape_slc::lranges<slc131, shape_slc::lrange0, slc0221>;
        using slice_shape224 = shape_slc::slice_shape_t<testShape, slices>;

        auto sview = v_slice<slices>(s423);
        using sslices = shape_slc::lranges<shape_slc::lrange0, shape_slc::lrange1<0>, shape_slc::lrange2<1, 3>>;
        auto ss_view = v_slice<sslices>(sview);
        auto css_view = x_slice<sslices>(sview);
        {
            using slectI = shape_idx::shape<1, 0, 1>;
            using mapI = shape_slc::map_slice_i_2_base_i_t<testShape, slices, slectI>;
            assert((get<slectI>(sview)) == (get<mapI>(s423)));
            auto to_v = v_slice<slices>(s423);
            assert((get<slectI>(to_v)) == (get<mapI>(s423)));
            set<slectI>(ss_view, 6.0f);
            using mapII = shape_slc::map_slice_i_2_base_i_t<slice_shape224, sslices, slectI>;
            assert((get<slectI>(css_view)) == (get<mapII>(sview)));
            assert((get<slectI>(css_view)) == 6.0f);
            using mapIII = shape_slc::map_slice_i_2_base_i_t<testShape, slices, mapII>;
            assert((get<mapII>(sview)) == (get<mapIII>(s423)));
            assert((get<mapII>(sview)) == 6.0f);
        }
    }
    // v_slice view traits
    {
        using namespace shape_slc;
        const float tf = 4.0f;
        T423 t423(one_24);
        using slices = lranges<lrange2<2, 4>, lrange1<0>, lrange2<0, 3>>;
        auto view = v_slice<slices>(t423);
        using T = decltype(view);
        static_assert(shape_idx::equal_v<dimension_t<T>, slice_shape_t<dimension_t<T423>, slices>>);
        traits::access<T, 0>::set(view, tf);
        assert((traits::access<T, 0>::get(view) == tf));
        static_assert(std::is_same_v<value_type_t<T>, float>);
    }
    // v_slice view
    {
        using T2223 = tensor<float, shape_idx::shape<2, 2, 2, 3>>;
        T2223 s2223(row_major);
        using testshape = dimension_t<T2223>;
        using slices = shape_slc::lranges<shape_slc::lrange2<0, 2>, shape_slc::lrangeN<1, 1, 1>, shape_slc::lrangeN<0, 0, 0>, shape_slc::lrange2<1, 3>>;
        using selectI = shape_idx::shape<0, 0, 0, 0>;
        using mapI = shape_slc::map_slice_i_2_base_i_t<testshape, slices, selectI>;

        auto v = v_slice<slices>(s2223);
        assert((get<selectI>(v)) == (get<mapI>(s2223)));
    }
    // slice_view math  inplace_element_wise_op tensor + slice_view 确定计算结果
    {
        using namespace shape_slc;
        T423 t423(one_24);
        T213 ele0(da0);
        using slices = lranges<lrange2<2, 4>, lrange1<0>, lrange2<0, 3>>;
        auto view = v_slice<slices>(t423);

        alg::inplace_element_wise_op<std::plus>(ele0, view);
        assert((ele0.get<0>() == da0[0] + 1));
        assert((ele0.get<1>() == da0[1] + 1));
        assert((ele0.get<2>() == da0[2] + 1));
        assert((ele0.get<3>() == da0[3] + 1));
        assert((ele0.get<4>() == da0[4] + 1));
        assert((ele0.get<5>() == da0[5] + 1));
    }
    // slice_view math inplace_element_wise_op slice_view + tensor  确定 view 的结果与原始数据一致
    {
        using namespace shape_slc;
        T423 t423(one_24);
        T213 ele0(da0);
        using slices = lranges<lrange2<2, 4>, lrange1<0>, lrange2<0, 3>>;
        auto view = v_slice<slices>(t423);
        using T = decltype(view);
        static_assert(shape_idx::equal_v<dimension_t<T>, slice_shape_t<dimension_t<T423>, slices>>);
        alg::inplace_element_wise_op<std::plus>(view, ele0);
        assert((view.get<0>() == da0[0] + 1));
        assert((view.get<1>() == da0[1] + 1));
        assert((view.get<2>() == da0[2] + 1));
        assert((view.get<3>() == da0[3] + 1));
        assert((view.get<4>() == da0[4] + 1));
        assert((view.get<5>() == da0[5] + 1));
        assert((get<map_slice_i_2_base_i_t<dimension_t<T423>, slices, shape_idx::map_linear_2_select_t<slice_shape_t<dimension_t<T423>, slices>, 0>>>(t423) == da0[0] + 1));
        assert((get<map_slice_i_2_base_i_t<dimension_t<T423>, slices, shape_idx::map_linear_2_select_t<slice_shape_t<dimension_t<T423>, slices>, 1>>>(t423) == da0[1] + 1));
        assert((get<map_slice_i_2_base_i_t<dimension_t<T423>, slices, shape_idx::map_linear_2_select_t<slice_shape_t<dimension_t<T423>, slices>, 2>>>(t423) == da0[2] + 1));
        assert((get<map_slice_i_2_base_i_t<dimension_t<T423>, slices, shape_idx::map_linear_2_select_t<slice_shape_t<dimension_t<T423>, slices>, 3>>>(t423) == da0[3] + 1));
        assert((get<map_slice_i_2_base_i_t<dimension_t<T423>, slices, shape_idx::map_linear_2_select_t<slice_shape_t<dimension_t<T423>, slices>, 4>>>(t423) == da0[4] + 1));
        assert((get<map_slice_i_2_base_i_t<dimension_t<T423>, slices, shape_idx::map_linear_2_select_t<slice_shape_t<dimension_t<T423>, slices>, 5>>>(t423) == da0[5] + 1));
    }

    {
        using namespace shape_slc;
        T423 t423(one_24);
        T213 ele0(da0);
        using slices = lranges<lrange2<2, 4>, lidx1<0>, lrange2<0, 3>>;
        auto view = v_slice<slices>(t423);
        using T = decltype(view);
        static_assert(shape_idx::equal_v<dimension_t<T>, slice_shape_t<dimension_t<T423>, slices>>);
        alg::inplace_element_wise_op<std::plus>(view, ele0);
        assert((view.get<0>() == da0[0] + 1));
        assert((view.get<1>() == da0[1] + 1));
        assert((view.get<2>() == da0[2] + 1));
        assert((view.get<3>() == da0[3] + 1));
        assert((view.get<4>() == da0[4] + 1));
        assert((view.get<5>() == da0[5] + 1));
        assert((get<map_slice_i_2_base_i_t<dimension_t<T423>, slices, shape_idx::map_linear_2_select_t<slice_shape_t<dimension_t<T423>, slices>, 0>>>(t423) == da0[0] + 1));
        assert((get<map_slice_i_2_base_i_t<dimension_t<T423>, slices, shape_idx::map_linear_2_select_t<slice_shape_t<dimension_t<T423>, slices>, 1>>>(t423) == da0[1] + 1));
        assert((get<map_slice_i_2_base_i_t<dimension_t<T423>, slices, shape_idx::map_linear_2_select_t<slice_shape_t<dimension_t<T423>, slices>, 2>>>(t423) == da0[2] + 1));
        assert((get<map_slice_i_2_base_i_t<dimension_t<T423>, slices, shape_idx::map_linear_2_select_t<slice_shape_t<dimension_t<T423>, slices>, 3>>>(t423) == da0[3] + 1));
        assert((get<map_slice_i_2_base_i_t<dimension_t<T423>, slices, shape_idx::map_linear_2_select_t<slice_shape_t<dimension_t<T423>, slices>, 4>>>(t423) == da0[4] + 1));
        assert((get<map_slice_i_2_base_i_t<dimension_t<T423>, slices, shape_idx::map_linear_2_select_t<slice_shape_t<dimension_t<T423>, slices>, 5>>>(t423) == da0[5] + 1));
    }

    // slice_view math inplace_shape_broadcasting_op slice_view + tensor 广播
    {
        using namespace shape_slc;
        T423 t423(one_24);
        T3 ele0(vv0);
        using slices213 = lranges<lrange2<2, 4>, lrange1<0>, lrange2<0, 3>>;
        auto view = v_slice<slices213>(t423);
        using T = decltype(view);
        static_assert(shape_idx::equal_v<dimension_t<T>, slice_shape_t<dimension_t<T423>, slices213>>);
        alg::inplace_shape_broadcasting_op<std::plus>(view, ele0);
        auto F = [&](auto i)
        {
            int n = i % 3;
            assert(view.get<i>() == 1 + vv0[n]);
            // std::cout << view.get<i>() << ":" << (1 + vv0[n]) << std::endl;
        };
        utls::for_range_i<shape_idx::prod_v<slice_shape_t<dimension_t<T423>, slices213>>>(F);
    }

    // slice_view math inplace_shape_broadcasting_op slice_view + scalar 广播
    {
        using namespace shape_slc;
        T423 t423(one_24);
        using slices213 = lranges<lrange2<2, 4>, lrange1<0>, lrange2<0, 3>>;
        auto view = v_slice<slices213>(t423);
        using T = decltype(view);
        static_assert(shape_idx::equal_v<dimension_t<T>, slice_shape_t<dimension_t<T423>, slices213>>);
        alg::inplace_shape_broadcasting_op<std::plus>(view, 3);
        auto F = [&](auto i)
        {
            int n = i % 3;
            assert(view.get<i>() == 1 + 3);
            // std::cout << view.get<i>() << ":" << (1 + 3) << ",";
        };
        utls::for_range_i<shape_idx::prod_v<slice_shape_t<dimension_t<T423>, slices213>>>(F);
    }

    {
        using namespace shape_slc;
        T423 t423(one_24);
        using slices23 = lranges<lrange2<2, 4>, lidx1<0>, lrange2<0, 3>>;
        auto view = v_slice<slices23>(t423);
        using T = decltype(view);
        static_assert(shape_idx::equal_v<dimension_t<T>, slice_shape_t<dimension_t<T423>, slices23>>);
        static_assert(std::is_same_v<dimension_t<T>, shape_idx::shape<2, 3>>);
        alg::inplace_shape_broadcasting_op<std::plus>(view, 3);
        auto F = [&](auto i)
        {
            int n = i % 3;
            assert(view.get<i>() == 1 + 3);
        };
        utls::for_range_i<shape_idx::prod_v<slice_shape_t<dimension_t<T423>, slices23>>>(F);
    }

    // slice_view math inplace_shape_broadcasting_op  assign scalar through slice_view 广播
    {
        using namespace shape_slc;
        T423 t423(one_24);
        using slices213 = lranges<lrange2<2, 4>, lrange1<0>, lrange2<0, 3>>;
        auto view = v_slice<slices213>(t423);
        using T = decltype(view);
        static_assert(shape_idx::equal_v<dimension_t<T>, slice_shape_t<dimension_t<T423>, slices213>>);
        alg::inplace_shape_broadcasting_op<functional::binary::pick_2nd>(view, 6);
        auto F = [&](auto i)
        {
            int n = i % 3;
            assert(view.get<i>() == 6);
            // std::cout << view.get<i>() << ":" << (6) << ",";
        };
        utls::for_range_i<shape_idx::prod_v<slice_shape_t<dimension_t<T423>, slices213>>>(F);
    }
}