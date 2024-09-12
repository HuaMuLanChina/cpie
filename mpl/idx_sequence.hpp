#ifndef PIE_GEOMETRY_MPL_IDX_SEQUENCE_HPP
#define PIE_GEOMETRY_MPL_IDX_SEQUENCE_HPP

#include <cstddef>
#include <utility>
#include <functional>
#include "concept.hpp"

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
                        List0::size() == List1::size() &&
                            std::equality_comparable_with<typename List0::value_type, typename List1::value_type>,
                        _AllT1<List0, List1, BinaryPred>,
                        _FalseHelper<>>::type;
                };

            } // namespace details

            template <typename T>
            using front_t = typename details::FrontT<T>::type;

            template <typename List, size_t N>
                requires(List::size() >= N)
            using nfront_t = typename details::NFrontT<List, N>::type;

            template <typename List, typename List::value_type Head>
            using push_front_t = typename details::PushFrontT<List, Head>::type;

            template <typename List>
            using pop_front_t = typename details::PopFrontT<List>::type;

            template <typename List, size_t N>
            using pop_nfront_t = typename details::NPopFrontT<List, N>::type;

            template <typename List, List::value_type Back>
            using push_back_t = typename details::PushBackT<List, Back>::type;

            /// @brief zero based select Nth element in List
            /// @tparam List idx_sequence type
            /// @tparam N
            template <typename List, int N>
            using nth_t = typename details::NthT<List, N>::type;

            /// @brief zero based remove Nth element in List
            /// @tparam List idx_sequence type
            /// @tparam N
            template <typename List, int N>
            using remove_nth_t = typename details::RemoveNth<List, N>::type;

            template <typename List>
            using reverse_t = typename details::ReverseT<List>::type;

            template <typename List>
            using back_t = typename details::BackT<List>::type;

            template <typename List, size_t N>
                requires(List::size() >= N)
            using nback_t = typename details::NBackT<List, N>::type;

            template <typename List>
            using pop_back_t = typename details::PopBackT<List>::type;

            template <typename List, size_t N>
            using pop_nback_t = typename details::NPopBackT<List, N>::type;

            template <typename List, template <typename> class UnaryPred>
            using filter = typename details::filterT<List, UnaryPred>::type;

            template <concepts::Integral T, T _Tcompared_to_value>
            using filter_x_compare_to = details::filter_x_compare_toT<T, _Tcompared_to_value>;

            template<typename List>
            constexpr bool is_all_zeros_v = std::is_same_v<typename details::repeatT<typename List::value_type,0,List::size()>::type,List>;

            template <typename List>
            constexpr bool is_empty_v = details::IsEmptyT<List>::value;

            template <typename List0, typename List1>
            constexpr bool equal_v = details::AllT<List0, List1, std::equal_to>::type::value;

            template <typename List0, typename List1>
            using concatenate_t = typename details::concatenateT<List0, List1>::type;

            template <concepts::Integral T, t_dimension I, size_t NumOfRepeats>
            using repeat_t = typename details::repeatT<T, I, NumOfRepeats>::type;

            /// @brief BinaryPred each of List0,List1 pair if all fullfill BinaryPred 比较空序列总是返回true
            /// @tparam List0 idx_sequence type
            /// @tparam List1 idx_sequence type
            /// @tparam BinaryPred Pred function
            template <typename List0, typename List1, template <typename> class BinaryPred>
            inline constexpr bool all_v = details::AllT<List0, List1, BinaryPred>::type::value;

            /// @brief 合法的shape每个索引不等于0,索引不能为空
            template <typename _Tshape>
            constexpr bool is_valid_shape_v = all_v<_Tshape, repeat_t<t_dimension,0, _Tshape::size()>, std::not_equal_to> && (!is_empty_v<_Tshape>);

            /// @brief 合法的选取每个索引大于等于0,且小于shape的每个索引,索引不能为空
            template <typename _Tshape, typename _Tselect>
            constexpr bool is_valid_select_v = is_valid_shape_v<_Tshape> &&
                                               all_v<_Tselect, repeat_t<t_dimension,0, _Tselect::size()>, std::greater_equal> &&
                                               all_v<_Tselect, _Tshape, std::less>;
        } // namespace idx_sequence
    } // namespace mpl
} // namespace cpie

#endif