#include "mpl/mpl_common_types.hpp"

namespace cpie
{
    namespace mpl
    {

        namespace idx_seq
        {
            /*
            TO DO: may impliment one lighter class list only with idx...
             */
            template <concepts::Integral T, T... Idx>
            using idx_sequence = std::integer_sequence<T, Idx...>;

            namespace details
            {
                template <typename List>
                struct FrontT;

                template <concepts::Integral T, T Head, T... Tails>
                struct FrontT<idx_sequence<T, Head, Tails...>>
                {
                    using type = std::integral_constant<T, Head>;
                };

                template <typename List, typename List::value_type Head>
                struct PushFrontT;

                template <concepts::Integral T, T Head, T... Tails>
                struct PushFrontT<idx_sequence<T, Tails...>, Head>
                {
                    using type = idx_sequence<T, Head, Tails...>;
                };

                template <typename List>
                struct PopFrontT;

                template <concepts::Integral T, T Head, T... Tails>
                struct PopFrontT<idx_sequence<T, Head, Tails...>>
                {
                    using type = idx_sequence<T, Tails...>;
                };

                template <typename List, typename List::value_type Back>
                struct PushBackT;

                template <concepts::Integral T, T Back, T... Heads>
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

                template <concepts::Integral T, T... Idx>
                struct ReverseT<idx_sequence<T, Idx...>>
                {
                    using _remove_front = typename PopFrontT<idx_sequence<T, Idx...>>::type;
                    using _front = FrontT<idx_sequence<T, Idx...>>::type;
                    using type = PushBackT<typename ReverseT<_remove_front>::type, _front::value>::type;
                };

                template <concepts::Integral T, T _I>
                struct ReverseT<idx_sequence<T, _I>>
                {
                    using type = idx_sequence<T, _I>;
                };

                template <concepts::Integral T>
                struct ReverseT<idx_sequence<T>>
                {
                    using type = idx_sequence<T>;
                };

                template <typename List>
                struct BackT;

                template <concepts::Integral T, T... Idx>
                struct BackT<idx_sequence<T, Idx...>> : BackT<typename PopFrontT<idx_sequence<T, Idx...>>::type> // 不能去掉typename 编译报错依赖名称不是类型
                {
                };

                template <concepts::Integral T, T Idx>
                struct BackT<idx_sequence<T, Idx>>
                {
                    using type = std::integral_constant<T, Idx>;
                };

                template <typename List>
                struct PopBackT
                {
                    using type = typename ReverseT<typename PopFrontT<typename ReverseT<List>::type>::type>::type;
                };

                template <typename List>
                struct IsEmptyT : std::false_type
                {
                };

                template <concepts::Integral T>
                struct IsEmptyT<idx_sequence<T>> : std::true_type
                {
                };

                template <typename T0, typename T1>
                struct concatenateT
                {
                };

                template <concepts::Integral T, T... Idx0, T... Idx1>
                struct concatenateT<idx_sequence<T, Idx0...>, idx_sequence<T, Idx1...>>
                {
                    using type = idx_sequence<T, Idx0..., Idx1...>;
                };

                template <concepts::Integral T, T I, size_t Repeat>
                struct repeatT
                {
                    using type = typename PushBackT<typename repeatT<T, I, Repeat - 1>::type, I>::type;
                };

                template <concepts::Integral T, T I>
                struct repeatT<T, I, 1>
                {
                    using type = idx_seq::idx_sequence<T, I>;
                };

                template <concepts::Integral T, T I>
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

                template <concepts::Integral T, T Head, T... Tails, size_t N>
                    requires(N > 1)
                struct NFrontT<idx_sequence<T, Head, Tails...>, N>
                {
                    using _tails = idx_sequence<T, Tails...>;
                    using _remains = typename NFrontT<_tails, N - 1>::type;
                    using type = typename PushFrontT<_remains, Head>::type;
                };

                template <concepts::Integral T, T Head, T... Tails>
                struct NFrontT<idx_sequence<T, Head, Tails...>, 1>
                {
                    using type = idx_sequence<T, Head>;
                };

                template <concepts::Integral T, T... Idx>
                struct NFrontT<idx_sequence<T, Idx...>, 0>
                {
                    using type = idx_sequence<T>;
                };

                template <typename List, size_t N>
                struct NBackT : ReverseT<typename NFrontT<typename ReverseT<List>::type, N>::type>
                {
                };

                template <concepts::Integral T, T... Idx>
                struct NBackT<idx_sequence<T, Idx...>, 0>
                {
                    using type = idx_sequence<T>;
                };

                template <typename List, size_t N, typename List::value_type Val>
                struct SetNth
                {
                    using _fronts = typename PushBackT<typename NFrontT<List, N>::type, Val>::type;
                    using _backs = typename NBackT<List, List::size() - N - 1>::type;
                    using type = typename concatenateT<_fronts, _backs>::type;
                };

                template <typename List, size_t N>
                struct RemoveNth
                {
                    using _fronts = typename NFrontT<List, N>::type;
                    using _backs = typename NBackT<List, List::size() - N - 1>::type;
                    using type = typename concatenateT<_fronts, _backs>::type;
                };

                template <typename _List, template <typename> class _UnaryPred>
                struct filterT;

                template <concepts::Integral T, T... Idx, template <typename> class _UnaryPred>
                struct filterT<idx_sequence<T, Idx...>, _UnaryPred>
                {
                    using _list = idx_sequence<T, Idx...>;
                    using _front = typename FrontT<_list>::type;
                    using _tails = typename PopFrontT<_list>::type;
                    using _remains = typename filterT<_tails, _UnaryPred>::type;
                    using type = std::conditional_t<
                        _UnaryPred<_front>::value,
                        _remains,
                        typename PushFrontT<_remains, _front::value>::type>;
                };

                template <concepts::Integral T, template <typename> class _UnaryPred>
                struct filterT<idx_sequence<T>, _UnaryPred>
                {
                    using type = idx_sequence<T>;
                };

                template <concepts::Integral T, T _Tcompared_to_value>
                struct filter_x_compare_toT
                {
                    template <typename _X>
                    struct is_equal_to : std::bool_constant<(_X::value == _Tcompared_to_value)>
                    {
                    };

                    template <typename _X>
                    struct is_greate_than : std::bool_constant<(_X::value > _Tcompared_to_value)>
                    {
                    };

                    template <typename _X>
                    struct is_less_than : std::bool_constant<(_X::value < _Tcompared_to_value)>
                    {
                    };
                };

                template <typename...>
                struct _FalseHelper
                {
                    using type = std::false_type;
                };

                template <typename List0, typename List1, typename _BinaryPred>
                struct _AllT0
                {
                    using type = std::bool_constant<
                        _BinaryPred{}(FrontT<List0>::type::value, FrontT<List1>::type::value) &&
                        _AllT0<typename PopFrontT<List0>::type, typename PopFrontT<List1>::type, _BinaryPred>::type::value>;
                };

                template <concepts::Integral T0, concepts::Integral T1, typename _BinaryPred>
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

                template <typename List0, typename List1, template <typename> class BinaryPred>
                struct AllT
                {
                    using type = std::conditional_t<
                        List0::size() == List1::size(),
                        _AllT1<List0, List1, BinaryPred>,
                        _FalseHelper<>>::type;
                };

            } // namespace details
        } // namespace idx_sequence
    } // namespace mpl
} // namespace cpie