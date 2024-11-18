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

    template <bool v>
    struct bool_constant_type
    {
        using type = std::bool_constant<v>;
    };

    template <typename... _Tbool_consts>
    struct all
    {
        using type = std::bool_constant<(_Tbool_consts::value && ...)>;
    };

    template <>
    struct all<>
    {
        using type = std::false_type;
    };

    template <typename... _Tbool_consts>
    struct any
    {
        using type = std::bool_constant<(_Tbool_consts::value || ...)>;
    };

    template <>
    struct any<>
    {
        using type = std::false_type;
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

    // template <typename T>
    // struct const_compare_to
    // {
    //     template <typename X, typename Y>
    //     struct equal_to
    //     {
    //         using type = std::is_same<X, T>;
    //     };

    //     template <typename X>
    //     struct not_equal_to
    //     {
    //         using type = std::bool_constant<std::is_same_v<X, T>>;
    //     };
    // };

    template <typename X, X _Tcompared_to_value>
    struct x_compare_to
    {
        template <X _X>
        struct equal_to
        {
            using type = std::bool_constant<(_X == _Tcompared_to_value)>;
        };

        template <X _X>
        struct not_equal_to
        {
            using type = std::bool_constant<(_X != _Tcompared_to_value)>;
        };

        template <X _X>
        struct greater
        {
            using type = std::bool_constant<(_X > _Tcompared_to_value)>;
        };

        template <X _X>
        struct greater_equal
        {
            using type = std::bool_constant<(_X >= _Tcompared_to_value)>;
        };

        template <X _X>
        struct less
        {
            using type = std::bool_constant<(_X < _Tcompared_to_value)>;
        };

        template <X _X>
        struct less_equal
        {
            using type = std::bool_constant<(_X <= _Tcompared_to_value)>;
        };
    };

    template <typename X, typename Y>
    struct x_compare_to_x
    {
        template <X _X, Y _Y>
        struct equal_to
        {
            using type = std::bool_constant<(_X == _Y)>;
        };

        template <X _X, Y _Y>
        struct not_equal_to
        {
            using type = std::bool_constant<(_X != _Y)>;
        };

        template <X _X, Y _Y>
        struct greater
        {
            using type = std::bool_constant<(_X > _Y)>;
        };

        template <X _X, Y _Y>
        struct greater_equal
        {
            using type = std::bool_constant<(_X >= _Y)>;
        };

        template <X _X, Y _Y>
        struct less
        {
            using type = std::bool_constant<(_X < _Y)>;
        };

        template <X _X, Y _Y>
        struct less_equal
        {
            using type = std::bool_constant<(_X <= _Y)>;
        };
    };

} // namespace cpie::mpl::common

#endif // CPIE_MPL_COMMON_TYPES_HPP