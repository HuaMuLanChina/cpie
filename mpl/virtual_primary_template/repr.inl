#include <iostream>
#include "type_name.hpp"
#include "mpl/shape.hpp"

namespace cpie
{
    namespace mpl
    {
        template <typename T>
        constexpr void repr(const T &v)
        {
            if constexpr (std::is_same_v<dimension_t<T>, shape_idx::shape<1>>)
            {
                std::cout << get_type_name(v) << ":";
            }
            else
            {
                std::cout << get_type_name(v) << std::endl;
            }
            std::cout << traits::repr<std::remove_cvref_t<T>>::str(v) << std::endl;
        }
    }
}