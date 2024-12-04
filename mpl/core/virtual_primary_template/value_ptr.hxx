#ifndef CPIE_MPL_CORE_VIRTUAL_PRIMARY_TEMPLATE_VALUE_PTR_HXX
#define CPIE_MPL_CORE_VIRTUAL_PRIMARY_TEMPLATE_VALUE_PTR_HXX

#include "value_type.hxx"

namespace cpie
{
    namespace traits
    {
        template <typename T>
        struct value_ptr
        {
            static auto ptr(const T &);
        };
    } // namespace traits

    template <typename T>
    auto value_ptr(const T &);
} /*end cpie::traits*/

#endif