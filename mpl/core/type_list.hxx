#ifndef CPIE_MPL_TYPE_LIST_HXX
#define CPIE_MPL_TYPE_LIST_HXX

#include <stddef.h>
#include "mpl/common_defines.hxx"

namespace cpie::mpl
{
    namespace type_list
    {
        template <typename... Types>
        struct typelist;

        namespace details
        {
            template <typename List>
            struct FrontT;

            template <typename List, typename T>
            struct PushFrontT;

            template <typename List>
            struct PopFrontT;

            template <typename List, template <typename> class UntilPred>
            struct PopFrontUntilT;

            template <typename List>
            struct ReverseT;

            template <typename List>
            struct BackT;

            template <typename List, typename T>
            struct PushBackT;

            template <typename List>
            struct PopBackT;

            template <typename List, template <typename> class UntilPred>
            struct PopBackUntilT;

            template <typename List>
            struct IsEmptyT;

            template <typename List, int N>
            struct NthT;

            template <typename List0, typename List1>
            struct concatenateT;

            template <typename T, size_t Repeat>
            struct repeatT;

            template <typename List, template <typename T> class MetaFun>
            struct transformT;

            template <typename List, template <typename X, typename Y> class F, typename I, bool = IsEmptyT<List>::value>
            struct accumulateT;

            template <typename List, template <typename X, typename Y> class Cmp, typename E, bool = IsEmptyT<List>::value>
            struct InsertSortedT;

            template <typename List, template <typename X, typename Y> class Cmp, bool = IsEmptyT<List>::value>
            struct InsertSortT;

            template <typename List>
            struct allT;

            template <typename List>
            struct anyT;

            template <typename T>
            struct accumulate_funcT;
        }

        template <typename List>
        constexpr bool is_list_v = false;

        template <typename... Types>
        constexpr bool is_list_v<typelist<Types...>> = true;

        template <typename List>
        using front_t = typename details::FrontT<List>::type;

        template <typename List, typename T>
        using push_front_t = typename details::PushFrontT<List, T>::type;

        template <typename List>
        using pop_front_t = typename details::PopFrontT<List>::type;

        template <typename List, template <typename> class UntilPred>
        using pop_front_until = details::PopFrontUntilT<List, UntilPred>;

        template <typename List, template <typename> class UntilPred>
        using pop_front_until_t = typename pop_front_until<List, UntilPred>::type;

        template <typename List>
        using reverse = details::ReverseT<List>;

        template <typename List>
        using reverse_t = typename reverse<List>::type;

        template <typename List>
        using back = details::BackT<List>;

        template <typename List>
        using back_t = typename back<List>::type;

        template <typename List, typename T>
        using push_back_t = typename details::PushBackT<List, T>::type;

        template <typename List>
        using pop_back = details::PopBackT<List>;

        template <typename List>
        using pop_back_t = typename pop_back<List>::type;

        template <typename List, template <typename> class UntilPred>
        using pop_back_until = details::PopBackUntilT<List, UntilPred>;

        template <typename List, template <typename> class UntilPred>
        using pop_back_until_t = typename pop_back_until<List, UntilPred>::type;

        template <typename List>
        using is_empty_v = typename details::IsEmptyT<List>::value;

        template <typename List, int N>
        using nth_t = typename details::NthT<List, N>::type;

        template <typename List0, typename List1>
        using concatenate_t = typename details::concatenateT<List0, List1>::type;

        template <typename T, size_t N>
        using repeat_t = typename details::repeatT<T, N>::type;

        template <typename List, template <typename T> class MetaFun>
        using transform_t = typename details::transformT<List, MetaFun>::type;

        template <typename List, template <typename X, typename Y> class F, typename I>
        using accumulate = typename details::accumulateT<List, F, I>::type;

        template <typename List, template <typename X, typename Y> class Cmp, typename E>
        using insert_sorted = details::InsertSortedT<List, Cmp, E>;

        template <typename List, template <typename X, typename Y> class Cmp, typename E>
        using insert_sorted_t = typename insert_sorted<List, Cmp, E>::type;

        template <typename List, template <typename X, typename Y> class Cmp>
        using insert_sort = details::InsertSortT<List, Cmp>;

        template <typename List, template <typename X, typename Y> class Cmp>
        using insert_sort_t = typename insert_sort<List, Cmp>::type;

        template <typename List>
        using all = details::allT<List>;

        template <typename List>
        using all_t = typename all<List>::type;

        template <typename List>
        using any_t = typename details::anyT<List>::type;

        template <typename T>
        using accumulate_func = details::accumulate_funcT<T>;

    } // namespace type_list

    namespace concepts
    {
        template <typename List>
        concept PieTypeList = type_list::is_list_v<List>;
    } // namespace concepts

} // namespace cpie

#endif