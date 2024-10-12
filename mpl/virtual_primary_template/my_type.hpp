#ifndef cPIE_MPL_virtual_primary_template_DATA_TYPE_HPP
#define cPIE_MPL_virtual_primary_template_DATA_TYPE_HPP

#include "tag.hpp"
#include "../mpl_common_defines.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace traits
        {
            template <typename T>
            struct my_type
            {
                PIE_GEOMETRY_MPL_NO_INIT(T)
            };
        }

        template <typename T>
        struct my_type
        {
            using _T = std::remove_cvref_t<T>;
            using type = typename traits::my_type<_T>::type;
        };

        template <typename T>
        using my_type_t = my_type<T>::type;
    } /*end mpl*/
} /*end cpie*/

#endif