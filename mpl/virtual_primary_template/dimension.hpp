#ifndef CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_DIMENSION_HPP
#define CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_DIMENSION_HPP

#include "mpl/mpl_common_defines.hpp"
#include "tag.hpp"
#include "mpl/idx_sequence.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace traits
        {
            /*
                Dimension of point
            */
            template <typename T>
            struct dimension;
            // {
            //     PIE_GEOMETRY_MPL_NO_INIT(T)
            // };
        }

        template <typename T>
        struct dimension : traits::dimension<std::remove_cvref_t<T>>
        {
        };

        template <typename T>
        using dimension_t = dimension<T>::type;

        // namespace concepts
        // {
        //     template<typename T>
        //     concept Dimensional = requires {dimension<T>::type;};
        // } // namespace concepts
    } /*end mpl*/
} /*end cpie*/
#endif