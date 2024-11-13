#ifndef CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_COORS_TYPE_HXX
#define CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_COORS_TYPE_HXX

#include "mpl/common_defines.hxx"

namespace cpie::mpl
{
    namespace traits
    {
        template <typename T>
        struct value_type;
    }

    template <typename T>
    struct value_type;

    template <typename T>
    using value_type_t = value_type<T>::type;
} /*end cpie::mpl*/
#endif