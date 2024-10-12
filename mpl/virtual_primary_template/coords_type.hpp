#ifndef CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_COORS_TYPE_HPP
#define CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_COORS_TYPE_HPP

#include "tag.hpp"
#include "../mpl_common_defines.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace traits
        {
            /*
                data type for point
            */
            template <typename T>
            struct data_type
            {
                PIE_GEOMETRY_MPL_NO_INIT(T)
            };
        }

        template <typename T>
        struct data_type
        {
            using _T = std::remove_cvref_t<T>;
            using type = typename traits::data_type<_T>::type;
        };

        template <typename T>
        using data_type_t = data_type<T>::type;
    } /*end mpl*/
} /*end cpie*/
#endif