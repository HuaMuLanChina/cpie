#ifndef PIE_GEOMETRY_MPL_REPR_HPP
#define PIE_GEOMETRY_MPL_REPR_HPP

namespace cpie
{
    namespace mpl
    {
        namespace traits
        {
            template <typename T>
            struct repr;
        }

        template <typename T>
        constexpr void repr(const T&v);
    }
}

#include "repr.inl"

#endif