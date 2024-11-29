#ifndef CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_TYPE_NAME_HXX
#define CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_TYPE_NAME_HXX

#include <string>
#include "mpl/common_defines.hxx"

namespace cpie
{
    namespace mpl
    {
        namespace traits
        {
            template <typename T>
            struct type_name
            {
                static std::string name();
            };
        }

        template <typename T>
        std::string type_name = traits::type_name<T>::name(); // constexpr 编译期可确定表达式 与 object的“常性”不是一回事

        template <typename T>
        std::string get_type_name(T &&);

        template <typename T>
        constexpr const char *type_name_full = typeid(T).name();

        template <typename T>
        std::string type_to_string();
    } /*end mpl*/
} /*end cpie*/

#endif // CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_TYPE_NAME_HXX