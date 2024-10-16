#ifndef CPIE_MPL_TENSOR_VIEWS_VIEW_MACROS_HPP
#define CPIE_MPL_TENSOR_VIEWS_VIEW_MACROS_HPP

#define CPIE_VIEW_TRAITS_DEFINE_IS_CONST(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS) \
    template <DEC_TEMPLATE_ARGS>                                                    \
    struct is_const<DEC_CLS> : std::false_type                                      \
    {                                                                               \
    };                                                                              \
    template <DEC_TEMPLATE_ARGS>                                                    \
    struct is_const<CONST_DEC_CLS> : std::true_type                                 \
    {                                                                               \
    };

#define CPIE_VIEW_TRAITS_DEFINE_IS_VIEW(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS) \
    template <DEC_TEMPLATE_ARGS>                                                   \
    struct is_view<DEC_CLS> : std::true_type                                       \
    {                                                                              \
    };                                                                             \
    template <DEC_TEMPLATE_ARGS>                                                   \
    struct is_view<CONST_DEC_CLS> : std::true_type                                 \
    {                                                                              \
    };

#define CPIE_VIEW_TRAITS_DEFINE_DIMENSION(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS) \
    template <DEC_TEMPLATE_ARGS>                                                     \
    struct dimension<DEC_CLS>                                                        \
    {                                                                                \
        using type = DEC_CLS::shape;                                                 \
    };                                                                               \
    template <DEC_TEMPLATE_ARGS>                                                     \
    struct dimension<CONST_DEC_CLS>                                                  \
    {                                                                                \
        using type = DEC_CLS::shape;                                                 \
    };

#define CPIE_VIEW_TRAITS_DEFINE_VALUE_TYPE(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS) \
    template <DEC_TEMPLATE_ARGS>                                                      \
    struct value_type<DEC_CLS>                                                        \
    {                                                                                 \
        using type = DEC_CLS::value_type;                                             \
    };                                                                                \
    template <DEC_TEMPLATE_ARGS>                                                      \
    struct value_type<CONST_DEC_CLS>                                                  \
    {                                                                                 \
        using type = CONST_DEC_CLS::value_type;                                       \
    };

#define CPIE_VIEW_TRAITS_DEFINE_ACCESS_KS(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS) \
    template <DEC_TEMPLATE_ARGS, t_dimension... K>                                   \
    struct access<DEC_CLS, K...>                                                     \
    {                                                                                \
        static constexpr decltype(auto) get(const DEC_CLS &p)                        \
        {                                                                            \
            return p.template get<K...>();                                           \
        }                                                                            \
        static void set(DEC_CLS &p, const value_type_t<DEC_CLS> &v)                  \
        {                                                                            \
            p.template set<K...>(v);                                                 \
        }                                                                            \
    };                                                                               \
    template <DEC_TEMPLATE_ARGS, t_dimension... K>                                   \
    struct access<CONST_DEC_CLS, K...>                                               \
    {                                                                                \
        static constexpr decltype(auto) get(const CONST_DEC_CLS &p)                  \
        {                                                                            \
            return p.template get<K...>();                                           \
        }                                                                            \
    };

#define CPIE_VIEW_TRAITS_DEFINE_ACCESS_K(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS) \
    template <DEC_TEMPLATE_ARGS, t_dimension K>                                     \
    struct access<DEC_CLS, K>                                                       \
    {                                                                               \
        static constexpr decltype(auto) get(const DEC_CLS &p)                       \
        {                                                                           \
            return p.template get<K>();                                             \
        }                                                                           \
        static void set(DEC_CLS &p, const value_type_t<DEC_CLS> &v)                 \
        {                                                                           \
            p.template set<K>(v);                                                   \
        }                                                                           \
    };                                                                              \
    template <DEC_TEMPLATE_ARGS, t_dimension K>                                     \
    struct access<CONST_DEC_CLS, K>                                                 \
    {                                                                               \
        static constexpr decltype(auto) get(const CONST_DEC_CLS &p)                 \
        {                                                                           \
            return p.template get<K>();                                             \
        }                                                                           \
    };

#define CPIE_VIEW_TRAITS_DEFINE_REPR(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS) \
    template <DEC_TEMPLATE_ARGS>                                                \
    struct repr<DEC_CLS>                                                        \
    {                                                                           \
        constexpr static std::string str(const DEC_CLS &v)                      \
        {                                                                       \
            return utls::shape_format(v);                                       \
        }                                                                       \
    };                                                                          \
    template <DEC_TEMPLATE_ARGS>                                                \
    struct repr<CONST_DEC_CLS>                                                  \
    {                                                                           \
        constexpr static std::string str(const CONST_DEC_CLS &v)                \
        {                                                                       \
            return utls::shape_format(v);                                       \
        }                                                                       \
    };

#define CPIE_VIEW_TRAITS_DEFINE_TYPE_NAME(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS, REPR_NAME)    \
    template <DEC_TEMPLATE_ARGS>                                                                   \
    struct type_name<DEC_CLS>                                                                      \
    {                                                                                              \
        inline constexpr static const std::string name()                                           \
        {                                                                                          \
            const std::string a = type_name<typename DEC_CLS::shape>::name();                      \
            const std::string b = ":" + a + type_name<typename DEC_CLS::value_type>::name();       \
            const std::string c = #REPR_NAME + b;                                                  \
            return c;                                                                              \
        }                                                                                          \
    };                                                                                             \
    template <DEC_TEMPLATE_ARGS>                                                                   \
    struct type_name<CONST_DEC_CLS>                                                                \
    {                                                                                              \
        inline constexpr static const std::string name()                                           \
        {                                                                                          \
            const std::string a = type_name<typename CONST_DEC_CLS::shape>::name();                \
            const std::string b = ":" + a + type_name<typename CONST_DEC_CLS::value_type>::name(); \
            const std::string c = #REPR_NAME + b;                                                  \
            return "c" + c;                                                                        \
        }                                                                                          \
    };

#define CPIE_VIEW_TRAITS_DEFINE_EMPTY
#define CPIE_MACRO_INVOKE(x, ...) x CPIE_VIEW_TRAITS_DEFINE_EMPTY(__VA_ARGS__)
/*
need 4 defines
1 CPIE_VIEW_TRAITS_DEFINE
2 CPIE_VIEW_TRAITS_DEFINE_TYPE_NAME
3 CPIE_VIEW_TRAITS_DEFINE_ACCESS_K/CPIE_VIEW_TRAITS_DEFINE_ACCESS_Ks
4 is_contiguous
*/
#define CPIE_VIEW_TRAITS_DEFINE(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)        \
    CPIE_VIEW_TRAITS_DEFINE_IS_CONST(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)   \
    CPIE_VIEW_TRAITS_DEFINE_IS_VIEW(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)    \
    CPIE_VIEW_TRAITS_DEFINE_DIMENSION(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)  \
    CPIE_VIEW_TRAITS_DEFINE_VALUE_TYPE(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS) \
    CPIE_VIEW_TRAITS_DEFINE_REPR(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)

#define CPIE_MACRO_INVOKE_CPIE_VIEW_TRAITS_DEFINE(...) CPIE_MACRO_INVOKE CPIE_VIEW_TRAITS_DEFINE_EMPTY(CPIE_VIEW_TRAITS_DEFINE, __VA_ARGS__)

#define CPIE_TEMPLATE_ARGS_DEC1(x) typename x
#define CPIE_TEMPLATE_ARGS_DEC2(x, y) typename x, CPIE_TEMPLATE_ARGS_DEC1(y)
#define CPIE_TEMPLATE_ARGS_DEC3(x, y, z) typename x, CPIE_TEMPLATE_ARGS_DEC2(y, z)
#define CPIE_TEMPLATE_ARGS_DEC4(x, y, z, w) typename x, CPIE_TEMPLATE_ARGS_DEC3(y, z, w)
#define CPIE_MACRO_INVOKE_CPIE_TEMPLATE_ARGS_DEC1(...) CPIE_MACRO_INVOKE CPIE_VIEW_TRAITS_DEFINE_EMPTY(CPIE_TEMPLATE_ARGS_DEC1, __VA_ARGS__)
#define CPIE_MACRO_INVOKE_CPIE_TEMPLATE_ARGS_DEC2(...) CPIE_MACRO_INVOKE CPIE_VIEW_TRAITS_DEFINE_EMPTY(CPIE_TEMPLATE_ARGS_DEC2, __VA_ARGS__)
#define CPIE_MACRO_INVOKE_CPIE_TEMPLATE_ARGS_DEC3(...) CPIE_MACRO_INVOKE CPIE_VIEW_TRAITS_DEFINE_EMPTY(CPIE_TEMPLATE_ARGS_DEC3, __VA_ARGS__)
#define CPIE_MACRO_INVOKE_CPIE_TEMPLATE_ARGS_DEC4(...) CPIE_MACRO_INVOKE CPIE_VIEW_TRAITS_DEFINE_EMPTY(CPIE_TEMPLATE_ARGS_DEC4, __VA_ARGS__)

#define CPIE_TEMPLATE_ARGS1(x) x
#define CPIE_TEMPLATE_ARGS2(x, y) x, CPIE_TEMPLATE_ARGS1(y)
#define CPIE_TEMPLATE_ARGS3(x, y, z) x, CPIE_TEMPLATE_ARGS2(y, z)
#define CPIE_TEMPLATE_ARGS4(x, y, z, w) x, CPIE_TEMPLATE_ARGS3(y, z, w)
#define CPIE_MACRO_INVOKE_CPIE_TEMPLATE_ARGS1(...) CPIE_MACRO_INVOKE CPIE_VIEW_TRAITS_DEFINE_EMPTY(CPIE_TEMPLATE_ARGS1, __VA_ARGS__)
#define CPIE_MACRO_INVOKE_CPIE_TEMPLATE_ARGS2(...) CPIE_MACRO_INVOKE CPIE_VIEW_TRAITS_DEFINE_EMPTY(CPIE_TEMPLATE_ARGS2, __VA_ARGS__)
#define CPIE_MACRO_INVOKE_CPIE_TEMPLATE_ARGS3(...) CPIE_MACRO_INVOKE CPIE_VIEW_TRAITS_DEFINE_EMPTY(CPIE_TEMPLATE_ARGS3, __VA_ARGS__)
#define CPIE_MACRO_INVOKE_CPIE_TEMPLATE_ARGS4(...) CPIE_MACRO_INVOKE CPIE_VIEW_TRAITS_DEFINE_EMPTY(CPIE_TEMPLATE_ARGS4, __VA_ARGS__)

#define CPIE_TEMPLATE_DEFINE_2(x, y) CPIE_VIEW_TRAITS_DEFINE(CPIE_MACRO_INVOKE_CPIE_TEMPLATE_ARGS2(x, y), CPIE_MACRO_INVOKE_CPIE_TEMPLATE_ARGS_DEC2(x, y))

// CPIE_MACRO_INVOKE(CPIE_TEMPLATE_ARGS2, T, S)
#endif