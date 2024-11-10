#ifndef CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_MASK_HPP
#define CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_MASK_HPP

#include <type_traits>
#include "value_type.hpp"
#include "expression.hpp"

namespace cpie::mpl
{
    namespace concepts
    {
        template <typename T>
        concept PieBoolTestalbe = requires(value_type_t<T> e) {
            (e) == !(!e); // bool(e) == !bool(!e)? refer to https://en.cppreference.com/w/cpp/concepts/boolean-testable
        };

        template <typename T>
        concept PieMask = PieBoolTestalbe<T>;

        template <typename T>
        concept PieBool = std::is_same_v<value_type_t<T>, bool>;

        template <typename T>
        concept PieBoolExp = PieBool<T> && PieExp<T>;
    } // namespace concepts
} /*end cpie::mpl*/

#endif // CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_MASK_HPP