#ifndef DPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_REPR_HPP
#define DPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_REPR_HPP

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