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

    template <typename X, X _Tcompared_to_value>
    template <X _X>
    struct x_compare_to<X, _Tcompared_to_value>::equal_to
    {
        using type = std::bool_constant<(_X == _Tcompared_to_value)>;
    };

    template <typename X, X _Tcompared_to_value>
    template <X _X>
    struct x_compare_to<X, _Tcompared_to_value>::not_equal_to
    {
        using type = std::bool_constant<(_X != _Tcompared_to_value)>;
    };

    template <typename X, X _Tcompared_to_value>
    template <X _X>
    struct x_compare_to<X, _Tcompared_to_value>::greater
    {
        using type = std::bool_constant<(_X > _Tcompared_to_value)>;
    };

    template <typename X, X _Tcompared_to_value>
    template <X _X>
    struct x_compare_to<X, _Tcompared_to_value>::greater_equal
    {
        using type = std::bool_constant<(_X >= _Tcompared_to_value)>;
    };

    template <typename X, X _Tcompared_to_value>
    template <X _X>
    struct x_compare_to<X, _Tcompared_to_value>::less
    {
        using type = std::bool_constant<(_X < _Tcompared_to_value)>;
    };

    template <typename X, X _Tcompared_to_value>
    template <X _X>
    struct x_compare_to<X, _Tcompared_to_value>::less_equal
    {
        using type = std::bool_constant<(_X <= _Tcompared_to_value)>;
    };

    template <typename X, typename Y>
    template <X _X, Y _Y>
    struct x_compare_to_x<X, Y>::equal_to
    {
        using type = std::bool_constant<(_X == _Y)>;
    };

    template <typename X, typename Y>
    template <X _X, Y _Y>
    struct x_compare_to_x<X, Y>::not_equal_to
    {
        using type = std::bool_constant<(_X != _Y)>;
    };

    template <typename X, typename Y>
    template <X _X, Y _Y>
    struct x_compare_to_x<X, Y>::greater
    {
        using type = std::bool_constant<(_X > _Y)>;
    };

    template <typename X, typename Y>
    template <X _X, Y _Y>
    struct x_compare_to_x<X, Y>::greater_equal
    {
        using type = std::bool_constant<(_X >= _Y)>;
    };

    template <typename X, typename Y>
    template <X _X, Y _Y>
    struct x_compare_to_x<X, Y>::less
    {
        using type = std::bool_constant<(_X < _Y)>;
    };

    template <typename X, typename Y>
    template <X _X, Y _Y>
    struct x_compare_to_x<X, Y>::less_equal
    {
        using type = std::bool_constant<(_X <= _Y)>;
    };

} // namespace cpie::mpl::common