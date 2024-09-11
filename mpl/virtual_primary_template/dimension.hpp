#ifndef PI_GEOMETRY_MPL_DIMENSION_HPP
#define PI_GEOMETRY_MPL_DIMENSION_HPP

#include "mpl_common_defines.hpp"
#include "tag.hpp"
#include "idx_sequence.hpp"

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
            struct dimension
            {
                PIE_GEOMETRY_MPL_NO_INIT(T)
            };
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