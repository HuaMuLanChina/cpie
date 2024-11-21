#include <iostream>
#include <utility>
#include "type_name.hpp"
#include "mpl/core/shape.hpp"

namespace cpie
{
    namespace mpl
    {
        template <typename T>
        constexpr void repr(T &&v)
        {
            if constexpr (std::is_same_v<dimension_t<std::remove_reference_t<T>>, shape_idx::shape<1>>)
            {
                std::cout << get_type_name(std::forward<T>(v)) << ":";
            }
            else
            {
                std::cout << get_type_name(std::forward<T>(v)) << std::endl;
            }
            std::cout << traits::repr<std::remove_reference_t<T>>::str(v) << std::endl;
        }
    }
}