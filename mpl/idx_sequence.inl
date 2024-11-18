
#include "type_list.hpp"
#include "common_types.hpp"

namespace cpie::mpl::idx_seq
{
    /*
    TO DO: may impliment one lighter class list only with idx...
     */
    template <concepts::PieIntegral T, T... Idx>
    using idx_sequence = std::integer_sequence<T, Idx...>;

    namespace details
    {
        template <typename List, t_axis AXIS>
        struct axisT
        {
            constexpr static size_t value = AXIS >= 0 ? AXIS : List::size() + AXIS;
        };

        template <typename T, T _From, T _To, T _Step, T _Stop>
        struct rangeT
        {
            using type = PushFrontT<typename rangeT<T, (_From + _Step), _To, _Step, _Stop>::type, _From>::type;
        };

        template <typename T, T _To, T _Step, T _Stop>
        struct rangeT<T, _Stop, _To, _Step, _Stop>
        {
            using type = std::conditional_t<(_Stop < _To), idx_sequence<T, _Stop>, idx_sequence<T>>;
        };

        template <typename List>
        struct FrontT;

        template <concepts::PieIntegral T, T Head, T... Tails>
        struct FrontT<idx_sequence<T, Head, Tails...>>
        {
            using type = std::integral_constant<T, Head>;
        };

        template <typename List, typename List::value_type Head>
        struct PushFrontT;

        template <concepts::PieIntegral T, T Head, T... Tails>
        struct PushFrontT<idx_sequence<T, Tails...>, Head>
        {
            using type = idx_sequence<T, Head, Tails...>;
        };

        template <typename List>
        struct PopFrontT;

        template <concepts::PieIntegral T, T Head, T... Tails>
        struct PopFrontT<idx_sequence<T, Head, Tails...>>
        {
            using type = idx_sequence<T, Tails...>;
        };

        template <typename List, template <typename List::value_type> class UntilPred>
        struct PopFrontUntilT
        {
            using type = std::conditional_t<
                UntilPred<FrontT<List>::type::value>::type::value,
                common::identity_type<List>,
                PopFrontUntilT<typename PopFrontT<List>::type, UntilPred>>::type;
        };

        template <typename T, template <T> class UntilPred>
        struct PopFrontUntilT<idx_sequence<T>, UntilPred>
        {
            using type = idx_sequence<T>;
        };

        template <typename List, typename List::value_type Back>
        struct PushBackT;

        template <concepts::PieIntegral T, T Back, T... Heads>
        struct PushBackT<idx_sequence<T, Heads...>, Back>
        {
            using type = idx_sequence<T, Heads..., Back>;
        };

        template <typename List, size_t N>
        struct NthT : public NthT<typename PopFrontT<List>::type, N - 1>
        {
        };

        template <typename List>
        struct NthT<List, 0> : public FrontT<List>
        {
        };

        template <typename List>
        struct ReverseT;

        template <concepts::PieIntegral T, T... Idx>
        struct ReverseT<idx_sequence<T, Idx...>>
        {
            using _remove_front = typename PopFrontT<idx_sequence<T, Idx...>>::type;
            using _front = FrontT<idx_sequence<T, Idx...>>::type;
            using type = PushBackT<typename ReverseT<_remove_front>::type, _front::value>::type;
        };

        template <concepts::PieIntegral T, T _I>
        struct ReverseT<idx_sequence<T, _I>>
        {
            using type = idx_sequence<T, _I>;
        };

        template <concepts::PieIntegral T>
        struct ReverseT<idx_sequence<T>>
        {
            using type = idx_sequence<T>;
        };

        template <typename List>
        struct BackT;

        template <concepts::PieIntegral T, T... Idx>
        struct BackT<idx_sequence<T, Idx...>> : BackT<typename PopFrontT<idx_sequence<T, Idx...>>::type> // 不能去掉typename 编译报错依赖名称不是类型
        {
        };

        template <concepts::PieIntegral T, T Idx>
        struct BackT<idx_sequence<T, Idx>>
        {
            using type = std::integral_constant<T, Idx>;
        };

        template <typename List>
        struct PopBackT
        {
            using type = typename ReverseT<typename PopFrontT<typename ReverseT<List>::type>::type>::type;
        };

        template <typename List, template <List::value_type> class UntilPred>
        struct PopBackUntilT
        {
            using type = std::conditional_t<
                UntilPred<BackT<List>::type::value>::type::value,
                common::identity_type<List>,
                PopBackUntilT<typename PopBackT<List>::type, UntilPred>>::type;
        };

        template <typename T, template <T> class UntilPred>
        struct PopBackUntilT<idx_sequence<T>, UntilPred>
        {
            using type = idx_sequence<T>;
        };

        template <typename List>
        struct IsEmptyT
        {
            using type = std::false_type;
        };

        template <typename T>
        struct IsEmptyT<idx_sequence<T>>
        {
            using type = std::true_type;
        };

        template <typename List, typename Tother>
        struct ToTypeT;

        template <concepts::PieIntegral T, T... Idx, typename Tother>
        struct ToTypeT<idx_sequence<T, Idx...>, Tother>
        {
            using type = idx_sequence<Tother, Idx...>;
        };

        template <typename T0, typename T1>
        struct concatenateT
        {
        };

        template <concepts::PieIntegral T, T... Idx0, T... Idx1>
        struct concatenateT<idx_sequence<T, Idx0...>, idx_sequence<T, Idx1...>>
        {
            using type = idx_sequence<T, Idx0..., Idx1...>;
        };

        template <concepts::PieIntegral T, T I, size_t Repeat>
        struct repeatT
        {
            using type = typename PushBackT<typename repeatT<T, I, Repeat - 1>::type, I>::type;
        };

        template <concepts::PieIntegral T, T I>
        struct repeatT<T, I, 1>
        {
            using type = idx_seq::idx_sequence<T, I>;
        };

        template <concepts::PieIntegral T, T I>
        struct repeatT<T, I, 0>
        {
            using type = idx_seq::idx_sequence<T>;
        };

        template <typename List, size_t N>
        struct NPopFrontT
            : NPopFrontT<typename PopFrontT<List>::type, N - 1>
        {
        };

        template <typename List>
        struct NPopFrontT<List, 0>
        {
            using type = List;
        };

        template <typename List, size_t N>
        struct NPopBackT : ReverseT<typename NPopFrontT<typename ReverseT<List>::type, N>::type>
        {
        };

        template <typename List, size_t N>
        struct NFrontT;

        template <concepts::PieIntegral T, T Head, T... Tails, size_t N>
            requires(N > 1)
        struct NFrontT<idx_sequence<T, Head, Tails...>, N>
        {
            using _tails = idx_sequence<T, Tails...>;
            using _remains = typename NFrontT<_tails, N - 1>::type;
            using type = typename PushFrontT<_remains, Head>::type;
        };

        template <concepts::PieIntegral T, T Head, T... Tails>
        struct NFrontT<idx_sequence<T, Head, Tails...>, 1>
        {
            using type = idx_sequence<T, Head>;
        };

        template <concepts::PieIntegral T, T... Idx>
        struct NFrontT<idx_sequence<T, Idx...>, 0>
        {
            using type = idx_sequence<T>;
        };

        template <typename List, size_t N>
        struct NBackT : ReverseT<typename NFrontT<typename ReverseT<List>::type, N>::type>
        {
        };

        template <concepts::PieIntegral T, T... Idx>
        struct NBackT<idx_sequence<T, Idx...>, 0>
        {
            using type = idx_sequence<T>;
        };

        template <typename List, typename List::value_type Val, t_axis At>
        struct FindT : FindT<typename PopFrontT<List>::type, Val, At + 1>
        {
        };

        template <concepts::PieIntegral T, T... Tails, T Val, t_axis At>
        struct FindT<idx_sequence<T, Val, Tails...>, Val, At>
        {
            using type = std::integral_constant<t_axis, At>;
        };

        template <concepts::PieIntegral T, T Val, t_axis At>
        struct FindT<idx_sequence<T>, Val, At>
        {
            using type = std::integral_constant<t_axis, -1>;
        };

        template <typename List, size_t N, typename List::value_type Val>
        struct SetNthT
        {
            using _fronts = typename PushBackT<typename NFrontT<List, N>::type, Val>::type;
            using _backs = typename NBackT<List, List::size() - N - 1>::type;
            using type = typename concatenateT<_fronts, _backs>::type;
        };

        template <typename List, typename NList, typename NVal>
        struct SetNValT;

        template <typename List, size_t NHead, size_t... NTails, typename List::value_type VHead, typename List::value_type... VTails>
        struct SetNValT<List, idx_sequence<size_t, NHead, NTails...>, idx_sequence<typename List::value_type, VHead, VTails...>>
        {
            using _changed = SetNthT<List, NHead, VHead>::type;
            using type = SetNValT<_changed, idx_sequence<size_t, NTails...>, idx_sequence<typename List::value_type, VTails...>>::type;
        };

        template <typename List>
        struct SetNValT<List, idx_sequence<size_t>, idx_sequence<typename List::value_type>>
        {
            using type = List;
        };

        template <typename List, size_t N, typename List::value_type Val>
        struct InsertNthT
        {
            using _fronts = typename PushBackT<typename NFrontT<List, N>::type, Val>::type;
            using _backs = typename NBackT<List, List::size() - N>::type;
            using type = typename concatenateT<_fronts, _backs>::type;
        };

        template <typename List, typename NPairs>
        struct InsertNValT;

        template <typename List, size_t HIndix, size_t... Indices, typename List::value_type HVals, typename List::value_type... Vals>
        struct InsertNValT<List, type_list::typelist<
                                     type_list::typelist<std::integral_constant<size_t, HIndix>, std::integral_constant<typename List::value_type, HVals>>,
                                     type_list::typelist<std::integral_constant<size_t, Indices>, std::integral_constant<typename List::value_type, Vals>>...>>
        {
            using _insertHead = InsertNthT<List, HIndix, HVals>::type;
            using _npair_tails = type_list::typelist<type_list::typelist<std::integral_constant<size_t, Indices>, std::integral_constant<typename List::value_type, Vals>>...>;
            using type = InsertNValT<_insertHead, _npair_tails>::type;
        };

        template <typename List>
        struct InsertNValT<List, type_list::typelist<>>
        {
            using type = List;
        };

        template <typename List, typename List::value_type Val>
        struct InsertSortedT
        {
            using _front = PopBackUntilT<List, common::x_compare_to<typename List::value_type, Val>::template less_equal>::type;
            using _back = PopFrontUntilT<List, common::x_compare_to<typename List::value_type, Val>::template greater>::type;
            using type = typename concatenateT<push_back_t<_front, Val>, _back>::type;
        };

        template <typename List>
        struct InsertSortT : InsertSortedT<typename InsertSortT<typename PopFrontT<List>::type>::type, FrontT<List>::type::value>
        {
        };

        template <typename T, T Val>
        struct InsertSortT<idx_sequence<T, Val>>
        {
            using type = idx_sequence<T, Val>;
        };

        template <typename List, size_t N>
        struct RemoveNthT
        {
            using _fronts = typename NFrontT<List, N>::type;
            using _backs = typename NBackT<List, List::size() - N - 1>::type;
            using type = typename concatenateT<_fronts, _backs>::type;
        };

        template <typename X, typename Y>
        struct _idx_sequence_cmp1st
        {
            using type = std::bool_constant<(type_list::front_t<X>::value) <= (type_list::front_t<Y>::value)>;
        };

        template <typename List, typename _From, typename _To>
        struct RepositionT;

        template <typename List, size_t... _fIndices, size_t... _tIndices>
        struct RepositionT<List, idx_sequence<size_t, _fIndices...>, idx_sequence<size_t, _tIndices...>>
        {
            using _range = u_range_to_t<List::size()>;
            using _remains = set_minus_t<_range, idx_sequence<size_t, _fIndices...>>;
            using _mapping = type_list::typelist<type_list::typelist<std::integral_constant<size_t, _tIndices>, std::integral_constant<size_t, _fIndices>>...>;
            using _sorted = type_list::insert_sort_t<_mapping, _idx_sequence_cmp1st>;
            using type = InsertNValT<_remains, _sorted>::type;
        };

        // template <typename List, size_t... _fIndices, typename _To>
        // struct RepositionT<List, idx_sequence<size_t, _fIndices...>, _To>
        // {
        //     using _vals = idx_sequence<typename List::value_type, NthT<List, _fIndices>::type::value...>;
        //     using type = set_nval_t<List, _To, _vals>;
        // };

        template <typename List>
        struct SumT;

        template <concepts::PieIntegral T, T... Idx>
        struct SumT<idx_sequence<T, Idx...>>
        {
            using type = std::integral_constant<T, (... + Idx)>;
        };

        template <typename List, typename List::value_type Value>
        struct CountValueT;

        template <concepts::PieIntegral T, T... Idx, T Value>
        struct CountValueT<idx_sequence<T, Idx...>, Value>
        {
            using _is_value = idx_sequence<T, (Idx == Value ? 1 : 0)...>;
            using type = std::integral_constant<T, SumT<_is_value>::type::value>;
        };

        template <typename List>
        struct IsUniqueT;

        template <typename T, T... Idx>
        struct IsUniqueT<idx_sequence<T, Idx...>>
        {
            using _unq = idx_sequence<T, CountValueT<idx_sequence<T, Idx...>, Idx>::type::value...>;
            using type = std::bool_constant<CountValueT<_unq, 1>::type::value == idx_sequence<T, Idx...>::size()>;
        };

        template <typename List0, typename List1>
        struct SetUnionT<List0, List1, false>
        {
            using _remove_front = PopFrontT<List1>::type;
            using _front = FrontT<List1>::type;
            using type = std::conditional_t<
                is_ele_in_v<List0, _front::value>,
                SetUnionT<List0, _remove_front>,
                SetUnionT<typename PushBackT<List0, _front::value>::type, _remove_front>>::type;
        };

        template <typename List0, typename List1>
        struct SetUnionT<List0, List1, true>
        {
            using type = List0;
        };

        template <typename List0, typename List1>
        struct SetIntersectT<List0, List1, false>
        {
            using _remove_front = PopFrontT<List1>::type;
            using _front = FrontT<List1>::type;
            using _intersect = SetIntersectT<List0, _remove_front>::type;
            using type = std::conditional_t<
                is_ele_in_v<List0, _front::value>,
                typename PushFrontT<_intersect, _front::value>::type,
                _intersect>;
        };

        template <typename List0, typename List1>
        struct SetIntersectT<List0, List1, true>
        {
            using type = idx_sequence<typename List0::value_type>;
        };

        template <typename List0, typename List1>
        struct SetMinusT<List0, List1, false>
        {
            using _remove_front = PopFrontT<List0>::type;
            using _front = FrontT<List0>::type;
            using _minus = SetMinusT<_remove_front, List1>::type;
            using type = std::conditional_t<
                is_ele_in_v<List1, _front::value>,
                _minus,
                typename PushFrontT<_minus, _front::value>::type>;
        };

        template <typename List0, typename List1>
        struct SetMinusT<List0, List1, true>
        {
            using type = idx_sequence<typename List0::value_type>;
        };

        template <typename _List, template <typename _List::value_type> class _UnaryPred>
        struct filterT;

        template <concepts::PieIntegral T, T... Idx, template <T> class _UnaryPred>
        struct filterT<idx_sequence<T, Idx...>, _UnaryPred>
        {
            using _list = idx_sequence<T, Idx...>;
            using _front = typename FrontT<_list>::type;
            using _tails = typename PopFrontT<_list>::type;
            using _remains = typename filterT<_tails, _UnaryPred>::type;
            using type = std::conditional_t<
                _UnaryPred<_front::value>::type::value,
                _remains,
                typename PushFrontT<_remains, _front::value>::type>;
        };

        template <concepts::PieIntegral T, template <T> class _UnaryPred>
        struct filterT<idx_sequence<T>, _UnaryPred>
        {
            using type = idx_sequence<T>;
        };

        template <typename List, template <typename List::value_type> class UnaryPred>
        struct allT;

        template <concepts::PieIntegral T, T... Idx, template <T> class UnaryPred>
        struct allT<idx_sequence<T, Idx...>, UnaryPred>
        {
            using _bool_types = type_list::typelist<typename UnaryPred<Idx>::type...>;
            using type = type_list::all_t<_bool_types>;
        };

        template <typename List0, typename List1, typename _BinaryPred>
        struct _AllT0
        {
            using type = std::bool_constant<
                _BinaryPred{}(FrontT<List0>::type::value, FrontT<List1>::type::value) &&
                _AllT0<typename PopFrontT<List0>::type, typename PopFrontT<List1>::type, _BinaryPred>::type::value>;
        };

        template <concepts::PieIntegral T0, concepts::PieIntegral T1, typename _BinaryPred>
        struct _AllT0<idx_sequence<T0>, idx_sequence<T1>, _BinaryPred>
        {
            using type = std::true_type;
        };

        template <typename List0, typename List1, template <typename> class BinaryPred>
        struct _AllT1
        {
            using _T0 = List0::value_type;
            using _T1 = List1::value_type;
            using _exact_type = std::common_type_t<_T0, _T1>;
            using type = _AllT0<List0, List1, BinaryPred<_exact_type>>::type;
        };

        template <concepts::PieIntegral T0, T0... Idx0, concepts::PieIntegral T1, T1... Idx1, template <T0, T1> class BinaryPred>
        struct all2T<idx_sequence<T0, Idx0...>, idx_sequence<T1, Idx1...>, BinaryPred>
        {
            using _bool_list = type_list::typelist<typename BinaryPred<Idx0, Idx1>::type...>;
            using type = type_list::all_t<_bool_list>;
        };

        template <concepts::PieIntegral T0, concepts::PieIntegral T1, template <T0, T1> class BinaryPred>
        struct all2T<idx_sequence<T0>, idx_sequence<T1>, BinaryPred>
        {
            using type = std::true_type;
        };

        template <typename List0, typename List1, template <typename> class BinaryPred>
        struct All2T
        {
            using type = std::conditional_t<
                List0::size() == List1::size(),
                _AllT1<List0, List1, BinaryPred>,
                common::false_type_helper<>>::type;
        };

        template <typename List0, typename List1>
        struct is_fit_in_rangeT;

        template <concepts::PieIntegral T0, T0... Idx0, concepts::PieIntegral T1, T1... Idx1>
        struct is_fit_in_rangeT<idx_sequence<T0, Idx0...>, idx_sequence<T1, Idx1...>>
        {
            using type = std::bool_constant<((Idx0 >= 0) && ...) && ((Idx0 < Idx1) && ...)>;
        };

    } // namespace details
} // namespace cpie::mpl::idx_seq