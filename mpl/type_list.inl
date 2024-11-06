
#include <type_traits>
#include "mpl/common_types.hpp"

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

                template <typename List, template <typename T> class MetaFun, bool Empty>
                struct transformT;

                template <typename List, template <typename T> class MetaFun>
                struct transformT<List, MetaFun, false> : public PushFrontT<typename transformT<typename PopFrontT<List>::type, MetaFun>::type, typename MetaFun<typename FrontT<List>::type>::type>
                {
                };

                template <typename List, template <typename T> class MetaFun>
                struct transformT<List, MetaFun, true>
                {
                    using type = List;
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

                // template <typename T>
                // template<typename X, typename Y>
                // struct accumulate_funcT<T>::all
                // {
                //     using type = std::false_type;
                // };

                // template <typename T>
                // struct accumulate_funcT<T>::all<std::true_type, T>
                // {
                //     using type = std::true_type;
                // };

            } // namespace details
        } // namespace TypeList
    } // namespace mpl
} // namespace cpie