#ifndef CPIE_MPL_TYPE_LIST_HPP
#define CPIE_MPL_TYPE_LIST_HPP

// #include <cstddef>
#include <stddef.h>
#include "common_defines.hpp"

namespace cpie
{
    namespace mpl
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

                template <typename List, typename T>
                struct PushBackT;

                template <typename List>
                struct IsEmptyT;

                template <typename List, int N>
                struct NthT;

                template <typename List0, typename List1>
                struct concatenateT;

                template <typename T, size_t Repeat>
                struct repeatT;

                template <typename List, template <typename T> class MetaFun, bool Empty = IsEmptyT<List>::value>
                struct transformT;

                template <typename List, template <typename X, typename Y> class F, typename I, bool = IsEmptyT<List>::value>
                struct accumulateT;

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

            template <typename List, typename T>
            using push_back_t = typename details::PushBackT<List, T>::type;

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

            template <typename List>
            using all_t = typename details::allT<List>::type;

            template <typename List>
            using any_t = typename details::anyT<List>::type;

            template <typename T>
            using accumulate_func = details::accumulate_funcT<T>;

        } // namespace TypeList

        namespace concepts
        {
            template <typename List>
            concept PieTypeList = type_list::is_list_v<List>;
        } // namespace concepts

    } // namespace mpl
} // namespace cpie

#include "type_list.inl"

#endif