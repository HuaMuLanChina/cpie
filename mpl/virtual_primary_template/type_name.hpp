#ifndef PIE_GEOMETRY_MPL_TYPE_NAME_HPP
#define PIE_GEOMETRY_MPL_TYPE_NAME_HPP

#include <string>
#include "mpl_common_defines.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace traits
        {
            template <typename T>
            struct type_name;
        }

        template <typename T>
        constexpr const std::string type_name = traits::type_name<std::remove_cvref_t<T>>::name(); // constexpr 编译期可确定表达式 与 object的“常性”不是一回事

        template <typename T>
        inline constexpr const std::string get_type_name(T&&);

        template <typename T>
        constexpr char *type_name_full = typeid(T).name();
    } /*end mpl*/
} /*end cpie*/


#include "type_name.inl"

#endif