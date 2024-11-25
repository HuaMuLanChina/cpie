#ifndef CPIE_MPL_IDX_SEQUENCE_HXX
#define CPIE_MPL_IDX_SEQUENCE_HXX

#include <stddef.h>
#include <functional>
#include "mpl/common_defines.hxx"
#include "mpl/common_concepts.hxx"
#include "mpl/common_types.hpp"

namespace cpie::mpl
{
    namespace idx_seq
    {
        template <concepts::PieIntegral T, T... Idx>
        using idx_sequence = std::integer_sequence<T, Idx...>;

        namespace details
        {
            template <typename _Tshape, t_axis AXIS>
            struct axisT;

            template <typename T, T _From, T _To, T _Step, T _Stop = ((_To - _From) / _Step) * _Step + _From>
            struct rangeT;

            template <typename List>
            struct FrontT;

            template <typename List, typename List::value_type Head>
            struct PushFrontT;

            template <typename List>
            struct PopFrontT;

            template <typename List, template <typename List::value_type> class UntilPred>
            struct PopFrontUntilT;

            template <typename List, typename List::value_type Back>
            struct PushBackT;

            template <typename List, size_t N>
            struct NthT;

            template <typename List>
            struct ReverseT;

            template <typename List>
            struct BackT;

            template <typename List>
            struct PopBackT;

            template <typename List, template <typename List::value_type> class UntilPred>
            struct PopBackUntilT;

            template <typename List>
            struct IsEmptyT;

            template <typename List, typename Tother>
            struct ToTypeT;

            template <typename T0, typename T1>
            struct concatenateT;

            template <concepts::PieIntegral T, T I, size_t Repeat>
            struct repeatT;

            template <typename List, size_t N>
            struct NPopFrontT;

            template <typename List, size_t N>
            struct NPopBackT;

            template <typename List, size_t N>
            struct NFrontT;

            template <typename List, size_t N>
            struct NBackT;

            template <typename List, typename List::value_type Val, t_axis At = 0>
            struct FindT;

            template <typename List, size_t N, typename List::value_type Val>
            struct SetNthT;

            template <typename List, typename NList, typename NVal>
            struct SetNValT;

            template <typename List, size_t N, typename List::value_type Val>
            struct InsertNthT;

            template <typename List, typename NPairs>
            struct InsertNValT;

            template <typename List, typename List::value_type Val>
            struct InsertSortedT;

            template <typename List>
            struct InsertSortT;

            template <typename List, size_t N>
            struct RemoveNthT;

            template <typename List, size_t N, size_t P>
            struct SwapT;

            template <typename List>
            struct SumT;

            template <typename List, typename List::value_type Value>
            struct CountValueT;

            template <typename List>
            struct IsUniqueT;

            template <typename List0, typename List1, bool = IsEmptyT<List1>::type::value>
            struct SetUnionT;

            template <typename List0, typename List1, bool = IsEmptyT<List1>::type::value>
            struct SetIntersectT;

            template <typename List0, typename List1, bool = IsEmptyT<List0>::type::value>
            struct SetMinusT;

            template <typename List0, typename List1, template <typename> class _MergeOp>
            struct MergeT;

            template <typename _List, template <typename _List::value_type> class _UnaryPred>
            struct filterT;

            template <typename List, template <typename List::value_type> class UnaryPred>
            struct allT;

            template <typename List0, typename List1, template <typename List0::value_type, typename List1::value_type> class BinaryPred>
            struct all2T;

            template <typename List0, typename List1, template <typename> class BinaryPred>
            struct All2T;

            template <typename List0, typename List1>
            struct is_fit_in_rangeT;

        } // namespace details

        template <typename List, t_axis AXIS>
        inline constexpr t_normalized_axis axis_v = details::axisT<List, AXIS>::value;

        template <typename T, T _From, T _To, T _Step>
        using range = details::rangeT<T, _From, _To, _Step>;

        template <typename T, T _From, T _To, T _Step>
        using range_t = typename range<T, _From, _To, _Step>::type;

        template <size_t _From, size_t _To, size_t _Step>
        using u_range_t = range_t<size_t, _From, _To, _Step>;

        template <size_t _To>
        using u_range_to_t = u_range_t<0, _To, 1>;

        template <typename List0, typename List1>
        using set_union = details::SetUnionT<List0, List1>;

        template <typename List0, typename List1>
        using set_union_t = typename set_union<List0, List1>::type;

        template <typename List0, typename List1>
        using set_intersect = details::SetIntersectT<List0, List1>;

        template <typename List0, typename List1>
        using set_intersect_t = typename set_intersect<List0, List1>::type;

        template <typename List0, typename List1>
        using set_minus = details::SetMinusT<List0, List1>;

        template <typename List0, typename List1>
        using set_minus_t = typename set_minus<List0, List1>::type;

        template <typename List0, typename List1, template <typename> class _MergeOp>
        using merge = details::MergeT<List0, List1, _MergeOp>;

        template <typename List0, typename List1, template <typename> class _MergeOp>
        using merge_t = typename merge<List0, List1, _MergeOp>::type;

        template <typename List>
        using front_t = typename details::FrontT<List>::type;

        template <typename List>
        constexpr auto front_v = front_t<List>::value;

        template <typename List, size_t N>
            requires(List::size() >= N)
        using nfront_t = typename details::NFrontT<List, N>::type;

        template <typename List, typename List::value_type Head>
        using push_front_t = typename details::PushFrontT<List, Head>::type;

        template <typename List>
        using pop_front_t = typename details::PopFrontT<List>::type;

        template <typename List, template <typename List::value_type> class UntilPred>
        using pop_front_until = details::PopFrontUntilT<List, UntilPred>;

        template <typename List, template <typename List::value_type> class UntilPred>
        using pop_front_until_t = typename pop_front_until<List, UntilPred>::type;

        template <typename List, size_t N>
        using pop_nfront_t = typename details::NPopFrontT<List, N>::type;

        template <typename List, List::value_type Back>
        using push_back_t = typename details::PushBackT<List, Back>::type;

        /// @brief zero based select Nth element in List
        /// @tparam List idx_sequence type
        /// @tparam N
        template <typename List, size_t N>
        using nth_t = typename details::NthT<List, N>::type;

        template <typename List, size_t N>
        constexpr auto nth_v = nth_t<List, N>::value;

        template <typename List, typename List::value_type Val>
        using find = details::FindT<List, Val>;

        template <typename List, typename List::value_type Val>
        using find_t = typename find<List, Val>::type;

        template <typename List, typename List::value_type Val>
        constexpr auto find_v = find_t<List, Val>::value;

        template <typename List, size_t N, typename List::value_type Val>
        using set_nth = details::SetNthT<List, N, Val>;

        template <typename List, size_t N, typename List::value_type Val>
        using set_nth_t = typename set_nth<List, N, Val>::type;

        template <typename List, typename NList, typename NVal>
        using set_nval = details::SetNValT<List, NList, NVal>;

        template <typename List, typename NList, typename NVal>
        using set_nval_t = typename set_nval<List, NList, NVal>::type;

        /// @brief remove Nth element in List
        /// @tparam List idx_sequence type
        /// @tparam N
        template <typename List, size_t N>
            requires(List::size() > N)
        using remove_nth_t = typename details::RemoveNthT<List, N>::type;

        template <typename List, size_t N, size_t P>
        using swap = details::SwapT<List, N, P>;

        template <typename List, size_t N, size_t P>
        using swap_t = typename swap<List, N, P>::type;

        template <typename List, typename NPairs>
        using insert_n_val = details::InsertNValT<List, NPairs>;

        template <typename List, typename NPairs>
        using insert_n_val_t = typename insert_n_val<List, NPairs>::type;

        template <typename List, size_t N, typename List::value_type Val>
        using insert_nth = details::InsertNthT<List, N, Val>;

        template <typename List, size_t N, typename List::value_type Val>
        using insert_nth_t = typename insert_nth<List, N, Val>::type;

        template <typename List, typename List::value_type Val>
        using insert_sorted = details::InsertSortedT<List, Val>;

        template <typename List, typename List::value_type Val>
        using insert_sorted_t = typename insert_sorted<List, Val>::type;

        template <typename List>
        using insert_sort = details::InsertSortT<List>;

        template <typename List>
        using insert_sort_t = typename insert_sort<List>::type;

        template <typename List>
        using reverse_t = typename details::ReverseT<List>::type;

        template <typename List>
        using back_t = typename details::BackT<List>::type;

        template <typename List>
        constexpr auto back_v = back_t<List>::value;

        template <typename List, size_t N>
            requires(List::size() >= N)
        using nback_t = typename details::NBackT<List, N>::type;

        template <typename List>
        using pop_back_t = typename details::PopBackT<List>::type;

        template <typename List, template <typename List::value_type> class UntilPred>
        using pop_back_until = details::PopBackUntilT<List, UntilPred>;

        template <typename List, template <typename List::value_type> class UntilPred>
        using pop_back_until_t = typename pop_back_until<List, UntilPred>::type;

        template <typename List, size_t N>
            requires(List::size() >= N)
        using pop_nback_t = typename details::NPopBackT<List, N>::type;

        template <typename List>
        using sum_t = typename details::SumT<List>::type;

        template <typename List>
        constexpr typename List::value_type sum_v = sum_t<List>::value;

        template <typename List, typename List::value_type Value>
        using count_value_t = typename details::CountValueT<List, Value>::type;

        template <typename List, typename List::value_type Value>
        constexpr typename List::value_type count_value_v = count_value_t<List, Value>::value;

        template <typename List, typename List::value_type Value>
        constexpr bool is_ele_in_v = count_value_v<List, Value> > 0;

        template <typename List>
        using is_unqiue = details::IsUniqueT<List>;

        template <typename List>
        using is_unqiue_t = typename is_unqiue<List>::type;

        template <typename List>
        constexpr bool is_unqiue_v = is_unqiue_t<List>::value;

        template <typename List, template <typename List::value_type> class UnaryPred>
        using filter_t = typename details::filterT<List, UnaryPred>::type;

        template <typename List>
        constexpr bool is_all_zeros_v = std::is_same_v<typename details::repeatT<typename List::value_type, 0, List::size()>::type, List>;

        template <typename List>
        using is_empty_t = details::IsEmptyT<List>::type;

        template <typename List>
        constexpr bool is_empty_v = is_empty_t<List>::value;

        template <typename List, typename Tother>
        using to_type = details::ToTypeT<List, Tother>;

        template <typename List, typename Tother>
        using to_type_t = typename to_type<List, Tother>::type;

        template <typename List0, typename List1>
            requires(List0::size() == List1::size())
        constexpr bool equal_v = details::all2T<List0, List1, common::x_compare_to_x<typename List0::value_type, typename List1::value_type>::template equal_to>::type::value;

        template <typename List0, typename List1>
        using concatenate_t = typename details::concatenateT<List0, List1>::type;

        template <concepts::PieIntegral T, t_dimension I, size_t NumOfRepeats>
        using repeat = details::repeatT<T, I, NumOfRepeats>;

        template <concepts::PieIntegral T, t_dimension I, size_t NumOfRepeats>
        using repeat_t = typename repeat<T, I, NumOfRepeats>::type;

        template <typename List, template <typename List::value_type> class UnaryPred>
        using all_t = typename details::allT<List, UnaryPred>::type;

        template <typename List, template <typename List::value_type> class UnaryPred>
        constexpr bool all_v = all_t<List, UnaryPred>::value;

        /// @brief BinaryPred each of List0,List1 pair if all fullfill BinaryPred 比较空序列总是返回true
        /// @tparam List0 idx_sequence type
        /// @tparam List1 idx_sequence type
        /// @tparam BinaryPred Pred function
        template <typename List0, typename List1, template <typename List0::value_type, typename List1::value_type> class BinaryPred>
            requires(List0::size() == List1::size())
        using all2_t = details::all2T<List0, List1, BinaryPred>::type;

        /// @brief BinaryPred each of List0,List1 pair if all fullfill BinaryPred 比较空序列总是返回true
        /// @tparam List0 idx_sequence type
        /// @tparam List1 idx_sequence type
        /// @tparam BinaryPred Pred function
        template <typename List0, typename List1, template <typename List0::value_type, typename List1::value_type> class BinaryPred>
            requires(List0::size() == List1::size())
        inline constexpr bool all2_v = all2_t<List0, List1, BinaryPred>::value;

        template <typename T>
        constexpr bool is_idx_sequence_v = false;

        template <concepts::PieIntegral T, T... Idx>
        constexpr bool is_idx_sequence_v<idx_sequence<T, Idx...>> = true;

        template <typename T>
        constexpr bool is_dimension_seq_v = false;

        template <t_dimension... Idx>
        constexpr bool is_dimension_seq_v<idx_sequence<t_dimension, Idx...>> = true;

        template <typename T>
        constexpr bool is_normalized_axis_seq_v = false;

        template <t_dimension... Idx>
        constexpr bool is_normalized_axis_seq_v<idx_sequence<t_normalized_axis, Idx...>> = true;

        template <typename T>
        constexpr bool is_aselect_seq_v = false;

        template <t_aselect... Idx>
        constexpr bool is_aselect_seq_v<idx_sequence<t_aselect, Idx...>> = true;

        /// @brief 合法的shape每个索引不等于0,索引不能为空
        template <typename _Tshape>
        using is_valid_shape_t = std::conditional_t<!is_empty_v<_Tshape>, all_t<_Tshape, common::x_compare_to<t_dimension, 0>::greater>, std::false_type>;

        /// @brief 合法的shape每个索引不等于0,索引不能为空
        template <typename _Tshape>
        constexpr bool is_valid_shape_v = is_valid_shape_t<_Tshape>::value;

        template <typename List0, typename List1>
        using is_fit_in_range = typename details::is_fit_in_rangeT<List0, List1>;

        /// @brief 合法的选取每个索引大于等于0,且小于shape的每个索引,索引不能为空
        template <typename _Tselect, typename _Tshape>
        using is_valid_select_t = typename std::conditional_t<
            _Tselect::size() == _Tshape::size(),
            is_fit_in_range<_Tselect, _Tshape>,
            common::false_type_helper<>>::type;

        /// @brief 合法的选取每个索引大于等于0,且小于shape的每个索引,索引不能为空
        template <typename _Tselect, typename _Tshape>
        constexpr bool is_valid_select_v = is_valid_select_t<_Tselect, _Tshape>::value;
    } // namespace idx_seq

    namespace concepts
    {
        template <typename T>
        concept PieSeq = idx_seq::is_idx_sequence_v<T>;
        
        template <typename T>
        concept PieDimensionSeq = idx_seq::is_dimension_seq_v<T>;

        template <typename T>
        concept PieAselectSeq = idx_seq::is_aselect_seq_v<T>;
    }

} // namespace cpie::mpl

#endif