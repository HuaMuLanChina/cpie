#include "mpl/common_defines.hxx"
#include "mpl/common_types.hpp"
#include "mpl/core/idx_sequence.hpp"
#include "idx_sequenceT.hpp"

#pragma region idx_sequence

using namespace cpie::mpl;

void test_Idx()
{
    using namespace idx_seq;
    {
        const t_dimension i0 = 0;
        const t_dimension i1 = 1;
        const t_dimension i2 = 2;
        const t_dimension i3 = 3;
        using T = idx_sequence<
            t_dimension,
            (std::integral_constant<t_dimension, i0>()),
            std::integral_constant<t_dimension, i1>::value,
            i2, i3>;
        using TR = idx_sequence<
            t_dimension,
            (std::integral_constant<t_dimension, i0>()),
            std::integral_constant<t_dimension, i1>::value,
            i2, i3>;
        static_assert(details::FrontT<T>::type::value == i0);
        static_assert(front_t<T>::type::value == i0);
        static_assert(!is_ele_in_v<idx_sequence<t_dimension, 2, 3, 4>, 5>);
        static_assert(is_ele_in_v<idx_sequence<t_dimension, 2, 3, 4>, 4>);
        static_assert(is_ele_in_v<idx_sequence<t_dimension, 2, 3, 4>, 3>);
        static_assert(is_ele_in_v<idx_sequence<t_dimension, 2, 3, 4>, 2>);
        static_assert(!is_ele_in_v<idx_sequence<t_dimension, 2, 3, 4>, 1>);
        static_assert(std::is_same_v<set_union_t<idx_sequence<t_dimension, 2, 5, 1>, idx_sequence<t_dimension, 2, 3, 4>>, idx_sequence<t_dimension, 2, 5, 1, 3, 4>>);
        static_assert(std::is_same_v<set_intersect_t<idx_sequence<t_dimension, 2, 5, 1>, idx_sequence<t_dimension, 2, 3, 4>>, idx_sequence<t_dimension, 2>>);
        static_assert(std::is_same_v<set_minus_t<idx_sequence<t_dimension, 2, 5, 1>, idx_sequence<t_dimension, 2, 3, 4>>, idx_sequence<t_dimension, 5, 1>>);
        static_assert(std::is_same_v<merge_t<idx_sequence<t_dimension, 2, 5, 1>, idx_sequence<t_dimension, 2, 3, 4>, std::plus>, idx_sequence<t_dimension, 4, 8, 5>>);
        static_assert(std::is_same_v<merge_t<idx_sequence<t_dimension, 2, 5, 1>, idx_sequence<t_dimension, 2, 3, 4>, std::multiplies>, idx_sequence<t_dimension, 4, 15, 4>>);
        static_assert(std::is_same_v<range_t<t_dimension, 2, 5, 1>, idx_sequence<t_dimension, 2, 3, 4>>);
        static_assert(std::is_same_v<range_t<t_dimension, 2, 5, 2>, idx_sequence<t_dimension, 2, 4>>);
        static_assert(std::is_same_v<u_range_to_t<5>, idx_sequence<t_dimension, 0, 1, 2, 3, 4>>);
        static_assert(equal_v<push_front_t<T, 4>, idx_sequence<t_dimension, 4, i0, i1, i2, i3>>);
        static_assert(equal_v<pop_front_t<T>, idx_sequence<t_dimension, i1, i2, i3>>);
        static_assert(equal_v<pop_front_until_t<T, common::x_compare_to<t_dimension, 2>::equal_to>, idx_sequence<t_dimension, i2, i3>>);
        static_assert(equal_v<pop_front_until_t<T, common::x_compare_to<t_dimension, 2>::greater_equal>, idx_sequence<t_dimension, i2, i3>>);
        static_assert(equal_v<pop_front_until_t<T, common::x_compare_to<t_dimension, 1>::greater>, idx_sequence<t_dimension, i2, i3>>);
        static_assert(equal_v<pop_back_t<T>, idx_sequence<t_dimension, i0, i1, i2>>);
        static_assert(equal_v<pop_back_t<idx_sequence<t_dimension, i0>>, idx_sequence<t_dimension>>);
        static_assert(equal_v<pop_back_until_t<T, common::x_compare_to<t_dimension, 2>::equal_to>, idx_sequence<t_dimension, i0, i1, i2>>);
        static_assert(equal_v<pop_back_until_t<T, common::x_compare_to<t_dimension, 2>::less_equal>, idx_sequence<t_dimension, i0, i1, i2>>);
        static_assert(equal_v<pop_back_until_t<T, common::x_compare_to<t_dimension, 3>::less>, idx_sequence<t_dimension, i0, i1, i2>>);
        static_assert(equal_v<insert_sorted_t<idx_sequence<t_dimension, 0, 1, 3, 5>, 2>, idx_sequence<t_dimension, 0, 1, 2, 3, 5>>);
        static_assert(equal_v<insert_sorted_t<idx_sequence<t_dimension, 0, 1, 3, 5>, 0>, idx_sequence<t_dimension, 0, 0, 1, 3, 5>>);
        static_assert(equal_v<insert_sorted_t<idx_sequence<t_dimension, 0, 1, 3, 5>, 5>, idx_sequence<t_dimension, 0, 1, 3, 5, 5>>);
        static_assert(equal_v<insert_sorted_t<idx_sequence<t_dimension, 0, 1, 3, 5>, 4>, idx_sequence<t_dimension, 0, 1, 3, 4, 5>>);
        static_assert(equal_v<insert_sort_t<idx_sequence<t_dimension, 0, 1, 3, 5>>, idx_sequence<t_dimension, 0, 1, 3, 5>>);
        static_assert(equal_v<insert_sort_t<idx_sequence<t_dimension, 5, 0, 1, 3>>, idx_sequence<t_dimension, 0, 1, 3, 5>>);
        static_assert(equal_v<insert_sort_t<idx_sequence<t_dimension, 3, 5, 0, 1>>, idx_sequence<t_dimension, 0, 1, 3, 5>>);
        static_assert(equal_v<insert_sort_t<idx_sequence<t_dimension, 3, 5, 1, 0>>, idx_sequence<t_dimension, 0, 1, 3, 5>>);
        using NPopFront2 = idx_sequence<t_dimension, 2, 3>;
        static_assert(equal_v<details::NPopFrontT<T, 2>::type, NPopFront2>);
        static_assert(equal_v<pop_nfront_t<T, 2>, NPopFront2>);
        using NRemoveLast2 = idx_sequence<t_dimension, 0, 1>;
        static_assert(equal_v<details::NPopBackT<T, 2>::type, NRemoveLast2>);
        static_assert(equal_v<pop_nback_t<T, 2>, NRemoveLast2>);
        using NRemoveLast3 = idx_sequence<t_dimension, 0>;
        static_assert(equal_v<pop_nback_t<T, 3>, NRemoveLast3>);
        using ENPTY = idx_sequence<t_dimension>;
        // static_assert(equal_v<pop_nback_t<T, 4>, ENPTY>);
        static_assert(equal_v<push_back_t<T, 4>, idx_sequence<t_dimension, i0, i1, i2, i3, 4>>);
        static_assert(equal_v<reverse_t<T>, idx_sequence<t_dimension, i3, i2, i1, i0>>);
        static_assert(details::BackT<T>::type::value == i3);
        static_assert(back_t<T>::value == i3);
        static_assert(equal_v<details::repeatT<t_dimension, 3, 4>::type, idx_sequence<t_dimension, 3, 3, 3, 3>>);
        static_assert(equal_v<repeat_t<t_dimension, 3, 4>, idx_sequence<t_dimension, 3, 3, 3, 3>>);
        using N0 = idx_sequence<t_dimension>;
        static_assert(equal_v<concatenate_t<T, TR>, idx_sequence<t_dimension, i0, i1, i2, i3, i0, i1, i2, i3>>);
        static_assert(equal_v<concatenate_t<T, N0>, T>);
        static_assert(equal_v<nfront_t<T, 0>, idx_sequence<t_dimension>>);
        static_assert(equal_v<nfront_t<T, 2>, idx_sequence<t_dimension, i0, i1>>);
        static_assert(equal_v<nfront_t<T, 3>, idx_sequence<t_dimension, i0, i1, i2>>);
        static_assert(equal_v<nfront_t<T, 4>, idx_sequence<t_dimension, i0, i1, i2, i3>>);
        static_assert(equal_v<nfront_t<T, 4>, idx_sequence<t_dimension, i0, i1, i2, i3>>);
        static_assert(equal_v<nback_t<T, 2>, idx_sequence<t_dimension, i2, i3>>);
        static_assert(equal_v<nback_t<T, 3>, idx_sequence<t_dimension, i1, i2, i3>>);
        static_assert(equal_v<nback_t<T, 4>, idx_sequence<t_dimension, i0, i1, i2, i3>>);
        static_assert(equal_v<nback_t<T, 0>, idx_sequence<t_dimension>>);

        static_assert(details::NthT<T, 2>::type::value == i2);
        static_assert(nth_t<T, 1>::value == i1);
        // static_assert(equal_v<remove_nth_t<T,0>, idx_sequence<t_dimension, i0,i1,i3>>);

        static_assert(std::is_same_v<set_nth_t<T, 2, 5>, idx_sequence<t_dimension, i0, i1, 5, i3>>);
        static_assert(find_t<T, 2>::value == 2);
        static_assert(equal_v<set_nth_t<T, 2, 5>, idx_sequence<t_dimension, i0, i1, 5, i3>>);
        static_assert(equal_v<set_nval_t<T, idx_sequence<size_t, 0, 2>, idx_sequence<size_t, 4, 5>>, idx_sequence<t_dimension, 4, i1, 5, i3>>);
        static_assert(equal_v<remove_nth_t<T, 2>, idx_sequence<t_dimension, i0, i1, i3>>);
        static_assert(equal_v<insert_nth_t<idx_sequence<t_dimension, i0, i1, i3>, 2, i2>, T>);
        static_assert(equal_v<remove_nth_t<T, axis_v<T, -2>>, idx_sequence<t_dimension, i0, i1, i3>>);
        static_assert(equal_v<remove_nth_t<T, 3>, idx_sequence<t_dimension, i0, i1, i2>>);
        static_assert(equal_v<swap_t<T, 0, 2>, idx_sequence<t_dimension, i2, i1, i0, i3>>);
        static_assert((sum_v<idx_sequence<t_dimension, i0, i1, i2, i3>> == (i0 + i1 + i2 + i3)));
        static_assert((count_value_v<idx_sequence<int, -1, i2, i3>, -1> == 1));
        static_assert((count_value_v<idx_sequence<t_dimension, i1, i2, i3>, i0> == 0));
        static_assert((count_value_v<idx_sequence<t_dimension, i0, i1, i2, i3>, i0> == 1));
        static_assert((count_value_v<idx_sequence<t_dimension, i0, i0, i2, i3>, i0> == 2));
        static_assert((count_value_v<idx_sequence<t_dimension, i0, i0, i0, i3>, i0> == 3));
        static_assert(is_unqiue_v<idx_sequence<t_dimension, i0, i1, i2, i3>>);
        static_assert(!is_unqiue_v<idx_sequence<t_dimension, i0, i0, i2, i3>>);
        static_assert(!is_unqiue_v<idx_sequence<t_dimension, i0, i0, i0, i3>>);
        static_assert(!is_unqiue_v<idx_sequence<t_dimension, i0, i0, i0, i0>>);
        static_assert(!all_v<idx_sequence<t_dimension, i0, i1, i2, i3>, cpie::mpl::common::x_compare_to<t_dimension, i1>::equal_to>);
        static_assert(all_v<idx_sequence<t_dimension, i1, i1, i1, i1>, cpie::mpl::common::x_compare_to<t_dimension, i1>::equal_to>);
        static_assert(all_v<idx_sequence<t_dimension, i1, i1, i1, i1>, cpie::mpl::common::x_compare_to<t_dimension, i0>::greater>);
        static_assert(all_v<idx_sequence<t_dimension, i1, i1, i1, i1>, cpie::mpl::common::x_compare_to<t_dimension, i2>::less>);
        static_assert(equal_v<filter_t<T, cpie::mpl::common::x_compare_to<t_dimension, 1>::equal_to>, idx_sequence<t_dimension, i0, i2, i3>>);
        static_assert(equal_v<filter_t<T, cpie::mpl::common::x_compare_to<t_dimension, 2>::greater>, idx_sequence<t_dimension, i0, i1, i2>>);
        static_assert(is_empty_v<N0>);
        static_assert(!is_empty_v<T>);
        static_assert(std::is_same_v<to_type_t<T, int>, idx_sequence<int, i0, i1, i2, i3>>);

        static_assert(is_all_zeros_v<idx_sequence<t_dimension, 0, 0, 0, 0>>);
        static_assert(!is_all_zeros_v<idx_sequence<t_dimension, 1, 0, 0, 0>>);
        static_assert(is_idx_sequence_v<idx_sequence<t_dimension, 1, 0, 0, 0>>);
        static_assert(!is_idx_sequence_v<float>);

        static_assert(std::equality_comparable_with<N0::value_type, N0::value_type>);
        static_assert(equal_v<N0, N0>);
        static_assert(std::equality_comparable_with<T::value_type, TR::value_type>);
        // std::conditional_t<T::size() == TR::size(), std::true_type, std::false_type>::value;

        static_assert(equal_v<T, TR>);
        static_assert(details::all2T<T, TR, cpie::mpl::common::x_compare_to_x<t_dimension, t_dimension>::equal_to>::type::value);
        static_assert(!details::all2T<T, TR, cpie::mpl::common::x_compare_to_x<t_dimension, t_dimension>::less>::type::value);

        // static_assert(!equal_v<T, N0>);
        const bool h = std::less<t_dimension>{}(2, 3);
        // details::_AllT0<T, TR, std::less<t_dimension>>::type;
        // details::_AllT1<T, TR, std::less>::_exact_type;
        // details::_AllT1<T, TR, std::less>::type;
        // details::AllT<T, TR, std::less>::type;
        // details::AllT<T, TR, std::equal_to>::type;

        static_assert(all2_v<T, TR, cpie::mpl::common::x_compare_to_x<t_dimension, t_dimension>::equal_to>);
        static_assert(!all2_v<T, TR, cpie::mpl::common::x_compare_to_x<t_dimension, t_dimension>::less>);
        static_assert(all2_v<T, TR, cpie::mpl::common::x_compare_to_x<t_dimension, t_dimension>::less_equal>);
        static_assert(!all2_v<T, TR, cpie::mpl::common::x_compare_to_x<t_dimension, t_dimension>::greater>);
        static_assert(all2_v<T, TR, cpie::mpl::common::x_compare_to_x<t_dimension, t_dimension>::greater_equal>);

        static_assert(all2_v<N0, N0, cpie::mpl::common::x_compare_to_x<t_dimension, t_dimension>::equal_to>);
        static_assert(all2_v<N0, N0, cpie::mpl::common::x_compare_to_x<t_dimension, t_dimension>::less>);
        static_assert(all2_v<N0, N0, cpie::mpl::common::x_compare_to_x<t_dimension, t_dimension>::less_equal>);
        static_assert(all2_v<N0, N0, cpie::mpl::common::x_compare_to_x<t_dimension, t_dimension>::greater>);
        static_assert(all2_v<N0, N0, cpie::mpl::common::x_compare_to_x<t_dimension, t_dimension>::greater_equal>);

        // static_assert(!all2_v<N0, TR, cpie::mpl::common::x_compare_to_x<t_dimension, t_dimension>::equal_to>);
        // static_assert(!all2_v<T, N0, cpie::mpl::common::x_compare_to_x<t_dimension, t_dimension>::less>);
        // static_assert(!all2_v<N0, TR, cpie::mpl::common::x_compare_to_x<t_dimension, t_dimension>::less_equal>);
        // static_assert(!all2_v<T, N0, cpie::mpl::common::x_compare_to_x<t_dimension, t_dimension>::greater>);
        // static_assert(!all2_v<T, N0, cpie::mpl::common::x_compare_to_x<t_dimension, t_dimension>::greater_equal>);
    } // namespace shape_idx
}
#pragma endregion