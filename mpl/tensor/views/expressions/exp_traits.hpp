#ifndef CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_EXP_TRAITS_HPP
#define CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_EXP_TRAITS_HPP

#define TRAITS_DEFINE(X)                                                         \
    template <>                                                                  \
    struct is_const<X> : std::true_type                                          \
    {                                                                            \
    };                                                                           \
    template <>                                                                  \
    struct is_contiguous<X> : std::false_type                                    \
    {                                                                            \
    };                                                                           \
    template <>                                                                  \
    struct is_view<X> : std::false_type                                          \
    {                                                                            \
    };                                                                           \
    template <>                                                                  \
    struct dimension<X>                                                          \
    {                                                                            \
        using type = typename X::shape;                                          \
    };                                                                           \
    template <t_dimension... K>                                                  \
    struct access<X, K...>                                                       \
    {                                                                            \
        static constexpr auto get(const X &p)                                    \
        {                                                                        \
            return p;                                                            \
        }                                                                        \
    };                                                                           \
    template <>                                                                  \
    struct value_type<X>                                                         \
    {                                                                            \
        using type = typename X::value_type;                                     \
    };                                                                           \
    template <>                                                                  \
    struct type_name<X>                                                          \
    {                                                                            \
        inline constexpr static const std::string name()                         \
        {                                                                        \
            const std::string a = type_name<typename X::shape>::name();          \
            const std::string b = a + type_name<typename X::value_type>::name(); \
            const std::string c = #X + b;                                        \
            return c;                                                            \
        }                                                                        \
    };                                                                           \
    template <>                                                                  \
    struct repr<X>                                                               \
    {                                                                            \
        static std::string str(const X &v)                                       \
        {                                                                        \
            return std::to_string(v);                                            \
        }                                                                        \
    };

#endif // CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_EXP_TRAITS_HPP