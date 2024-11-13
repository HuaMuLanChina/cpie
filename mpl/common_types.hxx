#ifndef CPIE_MPL_COMMON_TYPES_HXX
#define CPIE_MPL_COMMON_TYPES_HXX

#include <type_traits>

namespace cpie::mpl::common
{
    template <typename T>
    struct identity_type;

    template <bool v>
    struct bool_constant_type;

    template <typename... _Tbool_consts>
    struct all;

    template <typename... _Tbool_consts>
    struct any;

    template <typename...>
    struct false_type_helper;

    template <typename...>
    struct true_type_helper;

    template <typename X, X _Tcompared_to_value>
    struct x_compare_to
    {
        template <X _X>
        struct equal_to;

        template <X _X>
        struct not_equal_to;

        template <X _X>
        struct greater;

        template <X _X>
        struct greater_equal;

        template <X _X>
        struct less;

        template <X _X>
        struct less_equal;
    };

    template <typename X, typename Y>
    struct x_compare_to_x
    {
        template <X _X, Y _Y>
        struct equal_to;

        template <X _X, Y _Y>
        struct not_equal_to;

        template <X _X, Y _Y>
        struct greater;

        template <X _X, Y _Y>
        struct greater_equal;

        template <X _X, Y _Y>
        struct less;
        
        template <X _X, Y _Y>
        struct less_equal;
    };

} // namespace cpie::mpl::common

#endif // CPIE_MPL_COMMON_TYPES_HPP