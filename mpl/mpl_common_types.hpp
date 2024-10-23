#ifndef CPIE_MPL_MPL_COMMON_TYPES_HPP
#define CPIE_MPL_MPL_COMMON_TYPES_HPP

#include <type_traits>

namespace cpie::mpl::common
{
    // template <typename... _Tbool_consts>
    // struct all
    // {
    //     constexpr static bool value = _Tbool_consts::value&&...;
    // };

    // template <typename... _Tbool_consts>
    // struct any
    // {
    //     using type = std::bool_constant<_Tbool_consts::value || ...>;
    // };

    template <typename...>
    struct false_type_helper
    {
        using type = std::false_type;
    };

    template <typename...>
    struct true_type_helper
    {
        using type = std::false_type;
    };

    template <typename T>
    struct identity_type
    {
        using type = T;
    };
} // namespace cpie::mpl::common

#endif // CPIE_MPL_MPL_COMMON_TYPES_HPP