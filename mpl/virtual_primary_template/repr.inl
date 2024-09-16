#include <iostream>
#include "type_name.hpp"

namespace cpie
{
    namespace mpl
    {
        template <typename T>
        constexpr void repr(const T &v)
        {
            std::cout << get_type_name(v) << std::endl;
            traits::repr<std::remove_cvref_t<T>>::print(v);
        }
    }
}