#ifndef CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_MASK_HPP
#define CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_MASK_HPP

#include <type_traits>
#include "value_type.hpp"

namespace cpie::mpl
{
    namespace concepts
    {
        template <typename T>
        concept PieMask = std::is_same_v<value_type_t<T>, bool>;
    } // namespace concepts
} /*end cpie::mpl*/

#endif // CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_MASK_HPP