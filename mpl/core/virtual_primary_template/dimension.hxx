#ifndef CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_DIMENSION_HXX
#define CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_DIMENSION_HXX

#include "mpl/common_defines.hxx"
#include "mpl/core/idx_sequence.hxx"

namespace cpie::mpl
{
    namespace traits
    {
        /*
            shape of T
        */
        template <typename T>
        struct dimension;
    }

    template <typename T>
    struct dimension;

    template <typename T>
    using dimension_t = dimension<T>::type;

} /*end cpie::mpl*/
#endif