#ifndef CPIE_MPL_CONCEPTS_HXX
#define CPIE_MPL_CONCEPTS_HXX

#include <type_traits>
#include "mpl/core/virtual_primary_template/value_type.hxx"
#include "mpl/core/virtual_primary_template/expression.hxx"

/*splite with common_concepts for circular reference*/
namespace cpie::mpl::concepts
{
    template <typename T>
    concept PieBoolTestalbe = requires(value_type_t<T> e) {
        (e) == !(!e); // bool(e) == !bool(!e)? refer to https://en.cppreference.com/w/cpp/concepts/boolean-testable
    };

    template <typename T>
    concept PieBoolTestalbeRef = PieBoolTestalbe<std::remove_reference_t<T>>;

    template <typename T>
    concept PieMask = PieBoolTestalbe<T>;

    template <typename T>
    concept PieMaskRef = PieMask<std::remove_reference_t<T>>;

    template <typename T>
    concept PieBool = std::is_same_v<value_type_t<T>, bool>;

    template <typename T>
    concept PieBoolRef = PieBool<std::remove_reference_t<T>>;

    template <typename T>
    concept PieBoolExp = PieBool<T> && PieExp<T>;
} /*end cpie::mpl::concepts*/

#endif // CPIE_MPL_CONCEPTS_HXX