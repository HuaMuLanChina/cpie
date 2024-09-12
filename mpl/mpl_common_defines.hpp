#ifndef PIE_GEOMETRY_MPL_MPL_COMMON_DEFINES_HPP
#define PIE_GEOMETRY_MPL_MPL_COMMON_DEFINES_HPP

#include <cstddef>

//long name wish no confliction
#define PIE_GEOMETRY_MPL_NO_INIT(T) static_assert(sizeof(T)==0);
#define _NODISCARD [[nodiscard]]

namespace cpie
{
    namespace mpl
    {
        using t_dimension = size_t;
    } // namespace mpl
} // namespace cpie

#endif