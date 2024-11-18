#include "mpl/type_list.hpp"
#include <iostream>
#include <type_traits>
#include "mpl/slice.hpp"
#include "mpl/common_types.hpp"

using namespace cpie::mpl;
template <typename T>
struct isInt
{
    using type = std::is_same<T, int>;
};

template <typename T, typename U>
struct smallsize
{
    using type = std::bool_constant < sizeof(T) <= sizeof(U)>;
};

void test_type_list()
{
    using namespace type_list;
    {
        using lIF = typelist<int, float>;
        using ldvs = typelist<double, void, short>;
        static_assert(std::is_same_v<concatenate_t<lIF, ldvs>, typelist<int, float, double, void, short>>);
        static_assert(std::is_same_v<repeat_t<int, 3>, typelist<int, int, int>>);
        static_assert(is_list_v<lIF>);
        using T = cpie::mpl::views::shape_slc::_lrange1<3>;
        static_assert(!is_list_v<T>);
        static_assert(accumulate<typelist<int, int, int, int>, accumulate_func<int>::all, accumulate_func<int>::Iall>::value);
        static_assert(!accumulate<typelist<int, float, int, int>, accumulate_func<int>::all, accumulate_func<int>::Iall>::value);
        static_assert(!accumulate<typelist<int, int, float, int>, accumulate_func<int>::all, accumulate_func<int>::Iall>::value);
        static_assert(!accumulate<typelist<int, int, int, float>, accumulate_func<int>::all, accumulate_func<int>::Iall>::value);
        static_assert(!accumulate<typelist<int, float, int, float>, accumulate_func<int>::all, accumulate_func<int>::Iall>::value);
        static_assert(accumulate<typelist<int, float, int, int>, accumulate_func<float>::any, accumulate_func<float>::Iany>::value);
        static_assert(!accumulate<typelist<int, int, int, int>, accumulate_func<float>::any, accumulate_func<float>::Iany>::value);
    }

    {
        using List = typelist<int, int, int>;
        using is_all_int = transform_t<List, isInt>;
        static_assert(all_t<is_all_int>::value);
    }

    {
        using List = typelist<int, int, float>;
        using is_all_int = transform_t<List, isInt>;
        static_assert(!all_t<is_all_int>::value);
    }

    {
        using List = typelist<int, int, float>;
        using is_all_int = transform_t<List, isInt>;
        static_assert(any_t<is_all_int>::value);
    }

    {
        using List = typelist<float, float, float>;
        using is_all_int = transform_t<List, isInt>;
        static_assert(!any_t<is_all_int>::value);
    }

    {
        using List = typelist<float, int, float>;
        using type = pop_front_until_t<List, isInt>;
        static_assert(std::is_same_v<type, typelist<int, float>>);
    }

    {
        using List = typelist<float, int, int>;
        using type = reverse_t<List>;
        static_assert(std::is_same_v<type, typelist<int, int, float>>);
    }

    {
        using List = typelist<float, int, double>;
        using type = back_t<List>;
        static_assert(std::is_same_v<type, double>);
    }

    {
        using List = typelist<float, int, double>;
        using type = pop_back_t<List>;
        static_assert(std::is_same_v<type, typelist<float, int>>);
    }

    {
        using List = typelist<short, float, int, double>;
        using type = pop_back_until_t<List, isInt>;
        static_assert(std::is_same_v<type, typelist<short, float, int>>);
    }

    {
        using List = typelist<short, float, int, double, char>;
        using type = insert_sort_t<List, smallsize>;
        std::cout << sizeof(int) << ":" << sizeof(float) << std::endl;
        static_assert(std::is_same_v<type, typelist<char, short, float, int, double>>);
    }

    {
        using List = typelist<int, char, short, double>;
        using type = insert_sort_t<List, smallsize>;
        std::cout << sizeof(int) << ":" << sizeof(float) << std::endl;
        static_assert(std::is_same_v<type, typelist<char, short, int, double>>);
    }
}