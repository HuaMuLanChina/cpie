#include "shapeT.hpp"
#include "mpl/core/shape.hpp"
// #include <iostream>

void test_shape()
{
    using namespace cpie;
    {
        using namespace mpl;
        {
            using namespace shape_idx;
            {
                const t_dimension i0 = 0;
                const t_dimension i1 = 1;
                const t_dimension i2 = 2;
                const t_dimension i3 = 3;
                using T = shape<i0, i1, i2, i3>;
                using TR = shape<i0, i1, i2, i3>;
                // using N0 = shape<>;

                static_assert(idx_seq::details::FrontT<T>::type::value == i0);
                static_assert(front_t<T>::type::value == i0);
                static_assert(equal_v<idx_seq::details::PushFrontT<T, 4>::type, shape<4, i0, i1, i2, i3>>);
                static_assert(equal_v<push_front_t<T, 4>, shape<4, i0, i1, i2, i3>>);
                static_assert(equal_v<idx_seq::details::PopFrontT<T>::type, shape<i1, i2, i3>>);
                static_assert(equal_v<pop_front_t<T>, shape<i1, i2, i3>>);
                static_assert(equal_v<idx_seq::details::PushBackT<T, 4>::type, shape<i0, i1, i2, i3, 4>>);
                static_assert(equal_v<push_back_t<T, 4>, shape<i0, i1, i2, i3, 4>>);
                static_assert(idx_seq::details::NthT<T, 2>::type::value == i2);
                static_assert(nth_t<T, 1>::value == i1);
                static_assert(nth_t<T, axis_v<T, -3>>::value == i1);
                static_assert(std::is_same_v<insert_nth_t<T, 1, 9>, shape<i0, 9, i1, i2, i3>>);
                static_assert(equal_v<idx_seq::details::ReverseT<T>::type, shape<i3, i2, i1, i0>>);
                static_assert(equal_v<reverse_t<T>, shape<i3, i2, i1, i0>>);
                static_assert(back_t<T>::value == i3);
                static_assert(shape_equivalent_v<shape<i2, i1, i2, i3>, shape<i2, i2, i3>>);
                static_assert(shape_equivalent_v<shape<1>, shape<1>>);
                static_assert(shape_equivalent_v<shape<1, 1, 1, 1>, shape<1>>);
                static_assert(!is_empty_v<T>);

                static_assert(equal_v<dec_t<shape<1, 2, 3>, shape<0, 1, 2>>, shape<0, 1, 1>>);
                static_assert(equal_v<inc_t<shape<1, 2, 3>, shape<0, 1, 0>>, shape<0, 1, 1>>);

                static_assert(std::equality_comparable_with<T::value_type, TR::value_type>);

                static_assert(equal_v<T, TR>);

                static_assert(all2_v<T, TR, common::x_compare_to_x<t_dimension, t_dimension>::equal_to>);
                static_assert(!all2_v<T, TR, common::x_compare_to_x<t_dimension, t_dimension>::less>);
                static_assert(all2_v<T, TR, common::x_compare_to_x<t_dimension, t_dimension>::less_equal>);
                static_assert(!all2_v<T, TR, common::x_compare_to_x<t_dimension, t_dimension>::greater>);
                static_assert(all2_v<T, TR, common::x_compare_to_x<t_dimension, t_dimension>::greater_equal>);
                static_assert(equal_v<to_max_selection_idx<shape<1, 2, 3>>, shape<0, 1, 2>>);
                static_assert(all2_v<shape<1, 2, 3>, shape<0, 0, 0>, common::x_compare_to_x<t_dimension, t_dimension>::not_equal_to>);
                static_assert(!all2_v<shape<1, 0, 3>, shape<0, 0, 0>, common::x_compare_to_x<t_dimension, t_dimension>::not_equal_to>);
                static_assert(is_valid_shape_v<shape<1, 23>>);
                static_assert(!is_valid_shape_v<shape<1, 0>>);
                using valid = idx_seq::is_valid_shape_t<idx_seq::idx_sequence<t_dimension>>;
                static_assert(!idx_seq::is_valid_shape_t<idx_seq::idx_sequence<t_dimension>>::value);
                static_assert(is_valid_select_v<cpie::mpl::shape_idx::select<1, 2, 3>, shape<3, 4, 5>>);
                static_assert(is_valid_select_v<cpie::mpl::shape_idx::select<0, 2, 3>, shape<3, 4, 5>>);
                static_assert(!is_valid_select_v<cpie::mpl::shape_idx::select<3, 2, 3>, shape<3, 4, 5>>);
                // static_assert(!is_valid_select_v<shape<3,4,5>,cpie::mpl::shape_idx::select<-1,2,3>>);

                // 2*3*4
                /*
                 ****
                 ****
                 ****
                -
                 ****
                 ****
                 ****
                 */

                // 1*1*2 values
                // 18 = 1*3*4*1 + 1*4*1 + 2*1
                //-----(1)-------(1)-----(2)   as value;
                //-------(3*4*1)---(4*1)---(1)   as steps;
                /*
                 ****
                 ****
                 ****
                -
                 ****
                 **-*
                 ****
                 */
                const t_dimension shape0 = 2, shape1 = 3, shape2 = 4;
                const t_dimension sel0 = 1, sel1 = 1, sel2 = 2;

                const t_dimension prod_value = shape0 * shape1 * shape2;
                const t_dimension linear = sel0 * shape1 * shape2 + sel1 * shape2 + sel2;

                using shp = shape<shape0, shape1, shape2>;
                using sel = shape<sel0, sel1, sel2>;
                static_assert((axis_v<shp, -3> == 0));
                static_assert((axis_v<shp, -2> == 1));
                static_assert((axis_v<shp, -1> == 2));
                static_assert((axis_v<shp, 0> == 0));
                static_assert((axis_v<shp, 1> == 1));
                static_assert((axis_v<shp, 2> == 2));
                static_assert(std::is_same_v<shape_idx::select<1, 1, 1>, normalize_selection_t<shape<2, 3, 4>, aselect<-1, -2, 1>>>);
                static_assert(std::is_same_v<shape_idx::select<1, 2, 1>, normalize_selection_t<shape<2, 3, 4>, aselect<-1, 2, 1>>>);
                static_assert(std::is_same_v<shape_idx::select<0, 2, 1>, normalize_selection_t<shape<2, 3, 4>, aselect<-2, 2, 1>>>);
                static_assert(details::prodT<shp>::type::value == prod_value);
                static_assert(prod_v<shp> == prod_value);
                static_assert(prod_v<shape<6>> == 6);
                static_assert(prod_v<ashape<1, 2, 3, -1>> == -6);
                static_assert(std::is_same_v<normalize_shape_t<shape<12>, ashape<1, 2, 3, -1>>, shape<1, 2, 3, 2>>);
                static_assert(std::is_same_v<normalize_shape_t<shape<3, 4>, ashape<1, 2, 3, -1>>, shape<1, 2, 3, 2>>);
                static_assert(std::is_same_v<normalize_shape_t<shape<3, 4>, ashape<1, 2, -1, 3>>, shape<1, 2, 2, 3>>);
                static_assert(std::is_same_v<normalize_axis_selection_t<aselect<0, 3, -2, 4>, 6>, shape_idx::select<0, 3, 4, 4>>);
                static_assert(std::is_same_v<expand_dims_t<shape<2, 3, 4>, shape_idx::select<1, 4>>, shape<2, 1, 3, 4, 1>>);
                static_assert(std::is_same_v<expand_dims_t<shape<2, 3, 4>, insert_sort_t<shape_idx::select<4, 1>>>, shape<2, 1, 3, 4, 1>>);

                using moveshape = shape<3, 4, 5, 8, 9>;
                using moved_axis = moveaxis_t<shape_idx::axis_select<0, 2, 4>, shape_idx::axis_select<3, 0, 1>, moveshape::size()>;
                using moved_shape = shape_idx::shape<5, 9, 4, 3, 8>;
                static_assert(std::is_same_v<moved_axis, shape_idx::axis_select<2, 4, 1, 0, 3>>);
                static_assert(std::is_same_v<reorder_t<moveshape, moved_axis>, moved_shape>);
                static_assert(std::is_same_v<swap_axis_t<1, 3, 4>, shape_idx::axis_select<0, 3, 2, 1>>);
                static_assert(std::is_same_v<axis_transpose_t<4, true>, shape_idx::axis_select<0, 1, 3, 2>>);
                static_assert(std::is_same_v<axis_transpose_t<4, false>, shape_idx::axis_select<3, 2, 1, 0>>);
                static_assert(std::is_same_v<flip_t<shp, shape_idx::select<0, 1, 2>, shape_idx::axis_select<2>>, shape_idx::select<0, 1, 1>>);
                static_assert(std::is_same_v<flip_t<shp, shape_idx::select<0, 1, 2>, shape_idx::axis_select<1>>, shape_idx::select<0, 1, 2>>);
                static_assert(std::is_same_v<flip_t<shp, shape_idx::select<0, 1, 2>, shape_idx::axis_select<0>>, shape_idx::select<1, 1, 2>>);
                static_assert(std::is_same_v<flip_t<shp, shape_idx::select<0, 1, 2>, shape_idx::axis_select<0, 1>>, shape_idx::select<1, 1, 2>>);
                static_assert(std::is_same_v<repeat_axis_t<shp, shape_idx::shape<1, 2>, 0>, shape_idx::shape<3, 3, 4>>);
                static_assert(std::is_same_v<repeat_axis_mapping_t<shp, shape_idx::select<2, 2, 1>, shape_idx::shape<1, 2>, 0>, shape_idx::select<1, 2, 1>>);
                static_assert(std::is_same_v<repeat_axis_t<shp, shape_idx::shape<2>, 0>, shape_idx::shape<4, 3, 4>>);
                static_assert(std::is_same_v<repeat_axis_mapping_t<shp, shape_idx::select<1, 2, 1>, shape_idx::shape<2>, 0>, shape_idx::select<0, 2, 1>>);
                static_assert(std::is_same_v<repeat_axis_t<shp, shape_idx::shape<1, 1, 2>, 1>, shape_idx::shape<2, 4, 4>>);
                static_assert(std::is_same_v<repeat_axis_mapping_t<shp, shape_idx::select<1, 3, 1>, shape_idx::shape<1, 1, 2>, 1>, shape_idx::select<1, 2, 1>>);
                static_assert(std::is_same_v<repeat_axis_t<shape<1, 2, 3>, shape_idx::shape<2>, 0>, shape_idx::shape<2, 2, 3>>);
                static_assert(std::is_same_v<repeat_axis_mapping_t<shape<2, 2>, shape_idx::select<0, 0>, shape_idx::shape<3, 3>, 1>, shape_idx::select<0, 0>>);
                static_assert(std::is_same_v<repeat_axis_mapping_t<shape<2, 2>, shape_idx::select<0, 1>, shape_idx::shape<3, 3>, 1>, shape_idx::select<0, 0>>);
                static_assert(std::is_same_v<repeat_axis_mapping_t<shape<2, 2>, shape_idx::select<0, 2>, shape_idx::shape<3, 3>, 1>, shape_idx::select<0, 0>>);
                static_assert(std::is_same_v<repeat_axis_mapping_t<shape<2, 2>, shape_idx::select<0, 3>, shape_idx::shape<3, 3>, 1>, shape_idx::select<0, 1>>);
                static_assert(std::is_same_v<repeat_axis_mapping_t<shape<2, 2>, shape_idx::select<0, 4>, shape_idx::shape<3, 3>, 1>, shape_idx::select<0, 1>>);
                static_assert(std::is_same_v<repeat_axis_mapping_t<shape<2, 2>, shape_idx::select<0, 5>, shape_idx::shape<3, 3>, 1>, shape_idx::select<0, 1>>);
                static_assert(std::is_same_v<repeat_axis_mapping_t<shape<2, 2>, shape_idx::select<1, 0>, shape_idx::shape<3, 3>, 1>, shape_idx::select<1, 0>>);
                static_assert(std::is_same_v<repeat_axis_mapping_t<shape<2, 2>, shape_idx::select<1, 1>, shape_idx::shape<3, 3>, 1>, shape_idx::select<1, 0>>);
                static_assert(std::is_same_v<repeat_axis_mapping_t<shape<2, 2>, shape_idx::select<1, 2>, shape_idx::shape<3, 3>, 1>, shape_idx::select<1, 0>>);
                static_assert(std::is_same_v<repeat_axis_mapping_t<shape<2, 2>, shape_idx::select<1, 3>, shape_idx::shape<3, 3>, 1>, shape_idx::select<1, 1>>);
                static_assert(std::is_same_v<repeat_axis_mapping_t<shape<2, 2>, shape_idx::select<1, 4>, shape_idx::shape<3, 3>, 1>, shape_idx::select<1, 1>>);
                static_assert(std::is_same_v<repeat_axis_mapping_t<shape<2, 2>, shape_idx::select<1, 5>, shape_idx::shape<3, 3>, 1>, shape_idx::select<1, 1>>);
                static_assert(std::is_same_v<tile_shape_t<shape<2, 2>, shape_idx::shape<5>>, shape_idx::shape<2, 10>>);
                static_assert(std::is_same_v<tile_shape_t<shape<2, 2, 3>, shape_idx::shape<2, 5>>, shape_idx::shape<2, 4, 15>>);
                static_assert(std::is_same_v<tile_mapping_t<shape<2, 2, 3>, shape_idx::select<1, 2, 3>>, shape_idx::select<1, 0, 0>>);
                static_assert(std::is_same_v<tile_shape_t<shape<2, 2>, shape_idx::shape<1, 2, 3>>, shape_idx::shape<1, 4, 6>>);
                static_assert(std::is_same_v<tile_mapping_t<shape<2, 2>, shape_idx::select<0, 2, 3>>, shape_idx::shape<0, 1>>);
                static_assert(is_shape_1_v<shape<1>>);
                static_assert(!is_shape_1_v<shape<3>>);
                static_assert(!is_shape_1_v<shape<1, 2, 1>>);
                static_assert(std::is_same_v<transpose_t<shape<1, 2, 1>, false>, shape<1, 2, 1>>);
                static_assert(std::is_same_v<transpose_t<shape<1, 2, 1>, true>, shape<1, 1, 2>>);
                static_assert(std::is_same_v<transpose_t<shape<2, 1>, false>, shape<1, 2>>);
                static_assert(std::is_same_v<transpose_t<shape<2, 1>, true>, shape<1, 2>>);
                static_assert(std::is_same_v<transpose_t<shape<2>, false>, shape<2>>);
                static_assert(std::is_same_v<transpose_t<shape<2>, true>, shape<2>>);
                static_assert(equal_v<shape<1>, shape<1>>);
                static_assert(map_select_2_linear_v<shp, sel> == linear);
                static_assert(map_select_2_linear_v<shp, sel> == linear);
                static_assert(map_select_2_linear_v<shp, sel> == linear);
                static_assert(map_indices_2_linear_v<shp, 1, 1, 2> == linear);
                static_assert(map_indices_2_linear_v<shp, 0, 0, 1> == 1);
                static_assert(equal_v<map_linear_2_select_t<shp, map_select_2_linear_v<shp, sel>>, sel>);
                static_assert(equal_v<map_linear_2_select_t<shp, map_select_2_linear_v<shp, shape<1, 2, 3>>>, shape<1, 2, 3>>);
                static_assert(equal_v<map_linear_2_select_t<shp, map_select_2_linear_v<shp, shape<0, 2, 3>>>, shape<0, 2, 3>>);
                static_assert(equal_v<map_linear_2_select_t<shp, map_select_2_linear_v<shp, shape<0, 1, 3>>>, shape<0, 1, 3>>);
                static_assert(equal_v<map_linear_2_select_t<shp, map_select_2_linear_v<shp, shape<0, 0, 0>>>, shape<0, 0, 0>>);

                static_assert(is_covered_v<shape<2, 1, 3>, shape<3>>);
                static_assert(is_covered_v<shape<3, 4, 5>, shape<1, 2, 3>>);
                static_assert(!is_covered_v<shape<3, 4, 5>, shape<4, 2, 3>>);
                static_assert(equal_v<alignl_crop_t<shape<1, 2, 3, 4>, shape<2, 3, 4, 5, 6>>, shape<2, 3, 4, 5>>);
                static_assert(equal_v<alignr_crop_t<shape<1, 2, 3, 4>, shape<2, 3, 4, 5, 6>>, shape<3, 4, 5, 6>>);
                static_assert(equal_v<alignr_padding_t<shape<1, 2, 3, 4, 5>, shape<2, 3, 4>>, shape<1, 1, 2, 3, 4>>);
                static_assert(equal_v<alignl_padding0_t<shape<1, 2, 3, 4, 5>, shape<2, 3, 4>>, shape<2, 3, 4, 0, 0>>);
                static_assert(equal_v<broadcasting_correspondence_t<shape<2, 1, 3>, shape<3, 2, 4, 3>, cpie::mpl::shape_idx::select<1, 1, 3, 1>>, shape_idx::select<1, 0, 1>>);
                static_assert(equal_v<broadcasting_correspondence_t<shape<2, 3, 1, 4>, shape<3, 2, 4>, cpie::mpl::shape_idx::select<1, 1, 3>>, shape_idx::select<0, 1, 0, 3>>);
                // shape<3,4,1,2,4> with shape<5,2,1> broadcast into shape<3,4,5,2,4> use select<1,2,3,0,3> to select shape<3,4,1,2,4>/shape<5,2,1>
                static_assert(equal_v<map_back_broadcasting_select_t<shape<3, 4, 5, 2, 4>, cpie::mpl::shape_idx::select<1, 2, 3, 0, 3>, shape<3, 4, 1, 2, 4>>, cpie::mpl::shape_idx::select<1, 2, 0, 0, 3>>);
                static_assert(equal_v<map_back_broadcasting_select_t<shape<3, 4, 5, 2, 4>, cpie::mpl::shape_idx::select<1, 2, 3, 0, 3>, shape<5, 2, 1>>, cpie::mpl::shape_idx::select<3, 0, 0>>);
                static_assert(equal_v<broadcasting_shape_t<shape<3, 1, 3, 4, 1, 5>, shape<3, 3, 1, 4, 1, 5>>, shape<3, 3, 3, 4, 1, 5>>);
                static_assert(equal_v<broadcasting_shape_t<shape<3, 1, 3, 4, 1, 5>, shape<4, 1, 5>>, shape<3, 1, 3, 4, 1, 5>>);
                static_assert(equal_v<broadcasting_shape_t<shape<3, 1, 3, 4, 1, 5>, shape<2, 3, 4, 1, 5>>, shape<3, 2, 3, 4, 1, 5>>);
                static_assert(!is_shape_broadcasting_v<shape<2>, shape<2, 5>>);
                static_assert(is_shape_broadcasting_v<shape<1>, shape<1, 5>>);
                static_assert(is_shape_broadcasting_v<shape<1>, shape<1>>);
                static_assert(is_shape_broadcasting_v<shape<6>, shape<6>>);
                static_assert(is_shape_broadcasting_v<shape<5, 6>, shape<5, 6>>);
                static_assert(is_shape_broadcasting_v<shape<3, 4, 5, 6>, shape<4, 1, 6>>);
                static_assert(is_shape_broadcasting_v<shape<3, 1, 5, 6>, shape<3, 4, 1, 6>>);
                static_assert(is_shape_broadcasting_v<shape<3, 4, 5, 6>, shape<5, 6>>);
                static_assert(is_shape_broadcasting_v<shape<3, 4, 5, 6>, shape<5, 6>>);
                static_assert(is_shape_broadcasting_v<shape<3, 4, 5, 6>, shape<5, 6>>);
                static_assert(is_shape_broadcasting_v<shape<3, 4, 5, 6>, shape<1>>);
                static_assert(is_shape_broadcasting_v<shape<6, 1>, shape<1>>);
            } // namespace shape_idx
        } // namespace mpl
    } // namespace geo
}