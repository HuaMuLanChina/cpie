#ifndef CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_COORDS_SYS_HPP
#define CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_COORDS_SYS_HPP

#include "data_type.hpp"
#include "tag.hpp"
#include "../mpl_common_defines.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace cs
        {
            struct cartesian
            {
            };
        }

        namespace traits
        {

            template <typename T>
            struct coords_sys
            {
                PIE_GEOMETRY_MPL_NO_INIT(T)
            };
        }

        namespace dispatch
        {
            /// @brief coords_sys dispatch
            /// @tparam Tag 这个T可以不是point(边 等聚合类)，利用T获得point_type，再利用point_type获取coords_sys
            /// @tparam T 
            template <typename Tag, typename T>
            struct coords_sys
            {
                //利用Tag,T获得point_type 例如T如果是边
                using _pointT = data_type<Tag, T>::type;
                //再利用point_type获取coords_sys
                using type = coords_sys<traits::point_tag, _pointT>::type;
            };

            template <typename T>
            struct coords_sys<traits::point_tag, T>
            {
                using type = traits::coords_sys<T>::type;
            };
        }

        template <typename T>
        struct coords_sys
        {
            using _T = std::remove_cvref_t<T>;
            using type = typename dispatch::coords_sys<tag_t<_T>, _T>::type;
        };

        template <typename T>
        using coords_sys_t = coords_sys<T>::type;

    } /*end mpl*/
} /*end cpie*/

#endif