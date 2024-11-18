
#include <type_traits>
#include "mpl/common_types.hpp"

namespace cpie::mpl::type_list
{
    template <typename... Types>
    struct typelist
    {
        _NODISCARD static constexpr size_t size() noexcept
        {
            return sizeof...(Types);
        }
    };

    namespace details
    {
        template <typename List>
        struct FrontT;

        template <typename Head, typename... Tails>
        struct FrontT<typelist<Head, Tails...>>
        {
            using type = Head;
        };

        template <typename List, typename T>
        struct PushFrontT;

        template <typename NewHead, typename... Types>
        struct PushFrontT<typelist<Types...>, NewHead>
        {
            using type = typelist<NewHead, Types...>;
        };

        template <typename List>
        struct PopFrontT;

        template <typename Head, typename... Types>
        struct PopFrontT<typelist<Head, Types...>>
        {
            using type = typelist<Types...>;
        };

        template <typename List, template <typename> class UntilPred>
        struct PopFrontUntilT
        {
            using type = std::conditional_t<
                UntilPred<typename FrontT<List>::type>::type::value,
                common::identity_type<List>,
                PopFrontUntilT<typename PopFrontT<List>::type, UntilPred>>::type;
        };

        template <template <typename> class UntilPred>
        struct PopFrontUntilT<typelist<>, UntilPred>
        {
            using type = typelist<>;
        };

        template <typename List>
        struct ReverseT
        {
            using _remove_front = typename PopFrontT<List>::type;
            using _front = FrontT<List>::type;
            using type = PushBackT<typename ReverseT<_remove_front>::type, _front>::type;
        };

        template <typename T>
        struct ReverseT<typelist<T>>
        {
            using type = typelist<T>;
        };

        template <>
        struct ReverseT<typelist<>>
        {
            using type = typelist<>;
        };

        template <typename List>
        struct BackT;

        template <typename... Types>
        struct BackT<typelist<Types...>> : BackT<typename PopFrontT<typelist<Types...>>::type>
        {
        };

        template <typename T>
        struct BackT<typelist<T>>
        {
            using type = T;
        };

        template <typename List, typename T>
        struct PushBackT;

        template <typename T, typename... Types>
        struct PushBackT<typelist<Types...>, T>
        {
            using type = typelist<Types..., T>;
        };

        template <typename List>
        struct PopBackT
        {
            using type = typename ReverseT<typename PopFrontT<typename ReverseT<List>::type>::type>::type;
        };

        template <typename List, template <typename> class UntilPred>
        struct PopBackUntilT
        {
            using type = std::conditional_t<
                UntilPred<typename BackT<List>::type>::type::value,
                common::identity_type<List>,
                PopBackUntilT<typename PopBackT<List>::type, UntilPred>>::type;
        };

        template <template <typename> class UntilPred>
        struct PopBackUntilT<typelist<>, UntilPred>
        {
            using type = typelist<>;
        };

        template <typename List>
        struct IsEmptyT : std::false_type
        {
        };

        template <>
        struct IsEmptyT<typelist<>> : std::true_type
        {
        };

        template <typename List, int N>
        struct NthT : public NthT<typename PopFrontT<List>::type, N - 1>
        {
        };

        template <typename List>
        struct NthT<List, 0> : public FrontT<List>
        {
        };

        template <typename List0, typename List1>
        struct concatenateT
        {
        };

        template <typename... Types0, typename... Types1>
        struct concatenateT<typelist<Types0...>, typelist<Types1...>>
        {
            using type = typelist<Types0..., Types1...>;
        };

        template <typename T, size_t Repeat>
        struct repeatT
        {
            using type = typename PushBackT<typename repeatT<T, Repeat - 1>::type, T>::type;
        };

        template <typename T>
        struct repeatT<T, 0>
        {
            using type = typelist<>;
        };

        template <typename List, template <typename T> class MetaFun>
        struct transformT;

        template <typename... Types, template <typename T> class MetaFun>
        struct transformT<typelist<Types...>, MetaFun>
        {
            using type = typelist<typename MetaFun<Types>::type...>;
        };

        template <typename List, template <typename X, typename Y> class F, typename I, bool IsEmpty>
        struct accumulateT;

        template <typename List, template <typename X, typename Y> class F, typename I>
        struct accumulateT<List, F, I, false> : accumulateT<typename PopFrontT<List>::type, F, typename F<I, typename FrontT<List>::type>::type>
        {
        };

        template <typename List, template <typename X, typename Y> class F, typename I>
        struct accumulateT<List, F, I, true>
        {
            using type = I;
        };

        template <typename List, template <typename X, typename Y> class Cmp, typename E>
        struct InsertSortedT<List, Cmp, E, false>
        {
            using _front = std::conditional_t<Cmp<E, typename FrontT<List>::type>::type::value,
                                              E,
                                              typename FrontT<List>::type>;

            using _back = std::conditional_t<Cmp<E, typename FrontT<List>::type>::type::value,
                                             common::identity_type<List>,
                                             InsertSortedT<typename PopFrontT<List>::type, Cmp, E>>::type;

            using type = PushFrontT<_back, _front>::type;
        };

        template <typename List, template <typename X, typename Y> class Cmp, typename E>
        struct InsertSortedT<List, Cmp, E, true>
        {
            using type = typelist<E>;
        };

        template <typename List, template <typename X, typename Y> class Cmp>
        struct InsertSortT<List, Cmp, false> : InsertSortedT<typename InsertSortT<typename PopFrontT<List>::type, Cmp>::type, Cmp, typename FrontT<List>::type>
        {
        };

        template <typename List, template <typename X, typename Y> class Cmp>
        struct InsertSortT<List, Cmp, true>
        {
            using type = List;
        };

        template <typename... _Tbool_consts>
        struct allT<typelist<_Tbool_consts...>>
        {
            using type = common::all<_Tbool_consts...>::type;
        };

        template <typename... _Tbool_consts>
        struct anyT<typelist<_Tbool_consts...>>
        {
            using type = common::any<_Tbool_consts...>::type;
        };

        template <typename T>
        struct accumulate_funcT
        {
            template <typename X, typename Y>
            struct all
            {
                using type = std::false_type;
            };

            template <typename S>
            struct all<std::true_type, S>
            {
                using type = std::is_same<S, T>::type;
            };

            using Iall = std::true_type;

            template <typename X, typename Y>
            struct any
            {
                using type = std::false_type;
            };

            template <typename X>
            struct any<X, T>
            {
                using type = std::true_type;
            };

            template <typename Y>
            struct any<std::true_type, Y>
            {
                using type = std::true_type;
            };

            using Iany = std::false_type;
        };

    } // namespace details
} // namespace cpie::mpl::type_list