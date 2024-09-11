#ifndef PI_GEOMETRY_MPL_TAG_HPP
#define PI_GEOMETRY_MPL_TAG_HPP

#include "mpl_common_defines.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace traits
        {
            /*
                tag for dispatching
            */
            struct tensor_tag;
            struct point_tag;

            template <typename T>
            struct tag
            {
                PIE_GEOMETRY_MPL_NO_INIT(T)
            };
        } /*end traits*/

        template <typename T>
        struct tag : traits::tag<std::remove_cvref_t<T>>
        {
        };

        template <typename T>
        using tag_t = tag<T>::type;
    } /*end mpl*/
} /*end cpie*/

#endif