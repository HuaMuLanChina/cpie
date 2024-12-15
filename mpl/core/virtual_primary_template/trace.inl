#include <iostream>
#include "mpl/core/type_list.hpp"
#include "mpl/utls/for_range_i.hpp"
namespace cpie
{
    template <typename T>
    constexpr void trace(unsigned int depth)
    {
        using NO_REF = std::remove_reference_t<T>;
        std::cout << depth << ":" << type_name<NO_REF> << std::endl;
        if constexpr (concepts::tracible<NO_REF>)
        {
            trace<typename traits::trace<NO_REF>::type>(depth + 1);
        }
    }

    template <typename T>
    constexpr void trace(T &&v)
    {
        std::cout << "tracing as follow:" << std::endl;
        trace<std::remove_reference_t<T>>(0);
    }
}