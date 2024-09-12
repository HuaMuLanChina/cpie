#ifndef PI_GEOMETRY_MPL_TYPE_LIST_HPP
#define PI_GEOMETRY_MPL_TYPE_LIST_HPP

#include <cstddef>

namespace cpie
{
    namespace mpl
    {
        namespace type_list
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

                template <typename List, typename T>
                struct PushBackT;

                template <typename T, typename... Types>
                struct PushBackT<typelist<Types...>, T>
                {
                    using type = typelist<Types..., T>;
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
                struct repeatT<T,0>
                {
                    using type = typelist<>;
                };
            }

            template <typename List>
            using front_t = typename details::FrontT<List>::type;

            template <typename List, typename T>
            using push_front_t = typename details::PushFrontT<List,T>::type;

            template <typename List>
            using pop_front_t = typename details::PopFrontT<List>::type;

            template <typename List, typename T>
            using push_back_t = typename details::PushBackT<List,T>::type;

            template <typename List, int N>
            using nth_t = typename details::NthT<List, N>::type;

            template <typename List0, typename List1>
            using concatenate_t = typename details::concatenateT<List0, List1>::type;

            template<typename T, size_t N>
            using repeat_t = typename details::repeatT<T, N>::type;
            
        } // namespace TypeList
    } // namespace mpl
} // namespace cpie

#endif