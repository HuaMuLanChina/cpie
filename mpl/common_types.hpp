#ifndef CPIE_MPL_COMMON_TYPES_HPP
#define CPIE_MPL_COMMON_TYPES_HPP

#include <type_traits>

namespace cpie::mpl::common
{
    template <typename T>
    struct identity_type
    {
        using type = T;
    };

    template <typename... _Tbool_consts>
    struct all
    {
        using type = std::bool_constant<(_Tbool_consts::value && ...)>;
    };

    template <typename... _Tbool_consts>
    struct any
    {
        using type = std::bool_constant<(_Tbool_consts::value || ...)>;
    };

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

    template <typename X, X _Tcompared_to_value>
    struct x_compare_to
    {
        template <X _X>
        struct is_equal_to
        {
            using type = std::bool_constant<(_X == _Tcompared_to_value)>;
        };

        template <X _X>
        struct is_greate_than
        {
            using type = std::bool_constant<(_X > _Tcompared_to_value)>;
        };

        template <X _X>
        struct is_gteq_than
        {
            using type = std::bool_constant<(_X >= _Tcompared_to_value)>;
        };

        template <X _X>
        struct is_less_than
        {
            using type = std::bool_constant<(_X < _Tcompared_to_value)>;
        };

        template <X _X>
        struct is_lseq_than
        {
            using type = std::bool_constant<(_X <= _Tcompared_to_value)>;
        };
    };

    template <typename X, typename Y>
    struct x_compare_to_x
    {
        template <X _X, Y _Y>
        struct is_equal_to
        {
            using type = std::bool_constant<(_X == _Y)>;
        };

        template <X _X, Y _Y>
        struct is_greate_than
        {
            using type = std::bool_constant<(_X > _Y)>;
        };

        template <X _X, Y _Y>
        struct is_gteq_than
        {
            using type = std::bool_constant<(_X >= _Y)>;
        };

        template <X _X, Y _Y>
        struct is_less_than
        {
            using type = std::bool_constant<(_X < _Y)>;
        };

        template <X _X, Y _Y>
        struct is_lseq_than
        {
            using type = std::bool_constant<(_X <= _Y)>;
        };
    };

} // namespace cpie::mpl::common

#endif // CPIE_MPL_COMMON_TYPES_HPP