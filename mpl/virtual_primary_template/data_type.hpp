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
            struct data_type
            {
                PIE_GEOMETRY_MPL_NO_INIT(T)
            };
        }

        namespace dispatch
        {
            template <typename Tag, typename T>
            struct data_type
            {
                PIE_GEOMETRY_MPL_NO_INIT(T)
            };

            template <typename T>
            struct data_type<traits::point_tag, T>
            {
                using type = traits::data_type<T>::type;
            };

            template <typename T>
            struct data_type<traits::tensor_tag, T>
            {
                using type = traits::data_type<T>::type;
            };
        }

        template <typename T>
        struct data_type
        {
            using _T = std::remove_cvref_t<T>;
            using type = typename dispatch::data_type<typename tag<_T>::type, _T>::type;
        };

        template <typename T>
        using data_type_t = data_type<T>::type;
    } /*end mpl*/
} /*end cpie*/

#endif