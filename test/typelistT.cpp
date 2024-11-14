#include "mpl/type_list.hpp"
#include <type_traits>
#include "mpl/slice.hpp"

template <typename T>
struct isInt
{
    using type = std::is_same<T, int>;
};

static void test_type_list()
{
    using namespace cpie::mpl::type_list;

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
}