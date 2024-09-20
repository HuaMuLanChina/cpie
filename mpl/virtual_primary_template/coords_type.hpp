#ifndef CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_COORS_TYPE_HPP
#define CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_COORS_TYPE_HPP

#include "data_type.hpp"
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
            struct coords_type
            {
                PIE_GEOMETRY_MPL_NO_INIT(T)
            };
        }

        namespace dispatch
        {
            /// @brief coords_type dispatch
            /// @tparam Tag 这个T可以不是point(边 等聚合类)，利用T获得point_type，再利用point_type获取coords_type
            /// @tparam T 
            template <typename Tag, typename T>
            struct coords_type
            {
                //利用Tag,T获得point_type 例如T如果是边
                using _pointT = data_type<Tag, T>::type;
                //再利用point_type获取coords_type
                using type = coords_type<traits::point_tag, _pointT>::type;
            };

            template <typename T>
            struct coords_type<traits::point_tag, T>
            {
                using type = traits::coords_type<T>::type;
            };

            template <typename T>
            struct coords_type<traits::tensor_tag, T>
            {
                using type = traits::coords_type<T>::type;
            };
        }

        template <typename T>
        struct coords_type
        {
            using _T = std::remove_cvref_t<T>;
            using type = typename dispatch::coords_type<typename tag<_T>::type, _T>::type;
        };

        template <typename T>
        using coords_type_t = coords_type<T>::type;
    } /*end mpl*/
} /*end cpie*/
#endif