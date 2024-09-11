#include "mpl/type_list.hpp"
#include <type_traits>

static void test_type_list()
{
    using namespace cpie::mpl::type_list;

    
    using lIF = typelist<int,float>;
    using ldvs = typelist<double,void,short>;
    static_assert(std::is_same_v<concatenate_t<lIF,ldvs>, typelist<int,float,double,void,short>>);
    static_assert(std::is_same_v<repeat_t<int ,3>, typelist<int,int,int>>);
}