#ifndef CPIE_MPL_TENSOR_VIEWS_VIEW_MACROS_HPP
#define CPIE_MPL_TENSOR_VIEWS_VIEW_MACROS_HPP

#pragma region veiws decaration codes macros
/*-----------------VIEWS DECLARATION TEMPLATE MACROS-----------------*/
#define CPIE_VIEW_TRAITS_DECLARE_X0(X, DEC_CLS, DEC_TEMPLATE_ARGS) \
    template <DEC_TEMPLATE_ARGS>                                   \
    struct X<DEC_CLS>;

#define CPIE_VIEW_TRAITS_DECLARE_X1(X, CONST_DEC_CLS, DEC_TEMPLATE_ARGS) \
    template <DEC_TEMPLATE_ARGS>                                         \
    struct X<CONST_DEC_CLS>;

#define CPIE_VIEW_TRAITS_DECLARE_ACCESS_KS0(DEC_CLS, DEC_TEMPLATE_ARGS) \
    template <DEC_TEMPLATE_ARGS, t_dimension... K>                      \
    struct access<DEC_CLS, K...>;

#define CPIE_VIEW_TRAITS_DECLARE_ACCESS_KS1(CONST_DEC_CLS, DEC_TEMPLATE_ARGS) \
    template <DEC_TEMPLATE_ARGS, t_dimension... K>                            \
    struct access<CONST_DEC_CLS, K...>;

#define CPIE_VIEW_TRAITS_DECLARE_ACCESS_K0(DEC_CLS, DEC_TEMPLATE_ARGS) \
    template <DEC_TEMPLATE_ARGS, t_dimension K>                        \
    struct access<DEC_CLS, K>;

#define CPIE_VIEW_TRAITS_DECLARE_ACCESS_K1(CONST_DEC_CLS, DEC_TEMPLATE_ARGS) \
    template <DEC_TEMPLATE_ARGS, t_dimension K>                              \
    struct access<CONST_DEC_CLS, K>;

#define CPIE_VIEW_TRAITS_DECLARE_X(X, DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS) \
    CPIE_VIEW_TRAITS_DECLARE_X0(X, DEC_CLS, DEC_TEMPLATE_ARGS)                   \
    CPIE_VIEW_TRAITS_DECLARE_X1(X, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)

#define CPIE_VIEW_TRAITS_DECLARE_ACCESS_KS(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS) \
    CPIE_VIEW_TRAITS_DECLARE_ACCESS_KS0(DEC_CLS, DEC_TEMPLATE_ARGS)                   \
    CPIE_VIEW_TRAITS_DECLARE_ACCESS_KS1(CONST_DEC_CLS, DEC_TEMPLATE_ARGS)

#define CPIE_VIEW_TRAITS_DECLARE_ACCESS_K(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS) \
    CPIE_VIEW_TRAITS_DECLARE_ACCESS_K0(DEC_CLS, DEC_TEMPLATE_ARGS)                   \
    CPIE_VIEW_TRAITS_DECLARE_ACCESS_K1(CONST_DEC_CLS, DEC_TEMPLATE_ARGS)

#define CPIE_VIEW_TRAITS_DECLARE_KS(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)        \
    CPIE_VIEW_TRAITS_DECLARE_X(is_const, DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)   \
    CPIE_VIEW_TRAITS_DECLARE_X(is_view, DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)    \
    CPIE_VIEW_TRAITS_DECLARE_X(dimension, DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)  \
    CPIE_VIEW_TRAITS_DECLARE_X(value_type, DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS) \
    CPIE_VIEW_TRAITS_DECLARE_X(type_name, DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)  \
    CPIE_VIEW_TRAITS_DECLARE_X(repr, DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)       \
    CPIE_VIEW_TRAITS_DECLARE_ACCESS_KS(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)

#define CPIE_VIEW_TRAITS_DECLARE_K(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)         \
    CPIE_VIEW_TRAITS_DECLARE_X(is_const, DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)   \
    CPIE_VIEW_TRAITS_DECLARE_X(is_view, DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)    \
    CPIE_VIEW_TRAITS_DECLARE_X(dimension, DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)  \
    CPIE_VIEW_TRAITS_DECLARE_X(value_type, DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS) \
    CPIE_VIEW_TRAITS_DECLARE_X(type_name, DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)  \
    CPIE_VIEW_TRAITS_DECLARE_X(repr, DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)       \
    CPIE_VIEW_TRAITS_DECLARE_ACCESS_K(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)

#define CPIE_EXP_TRAITS_DECLARE_X CPIE_VIEW_TRAITS_DECLARE_X0
#define CPIE_EXP_TRAITS_DECLARE_ACCESS_KS CPIE_VIEW_TRAITS_DECLARE_ACCESS_KS0
#define CPIE_EXP_TRAITS_DECLARE_ACCESS_K CPIE_VIEW_TRAITS_DECLARE_ACCESS_K0

#define CPIE_EXP_TRAITS_DECLARE_KS(DEC_CLS, DEC_TEMPLATE_ARGS)        \
    CPIE_EXP_TRAITS_DECLARE_X(is_const, DEC_CLS, DEC_TEMPLATE_ARGS)   \
    CPIE_EXP_TRAITS_DECLARE_X(is_view, DEC_CLS, DEC_TEMPLATE_ARGS)    \
    CPIE_EXP_TRAITS_DECLARE_X(dimension, DEC_CLS, DEC_TEMPLATE_ARGS)  \
    CPIE_EXP_TRAITS_DECLARE_X(value_type, DEC_CLS, DEC_TEMPLATE_ARGS) \
    CPIE_EXP_TRAITS_DECLARE_X(type_name, DEC_CLS, DEC_TEMPLATE_ARGS)  \
    CPIE_EXP_TRAITS_DECLARE_X(repr, DEC_CLS, DEC_TEMPLATE_ARGS)       \
    CPIE_EXP_TRAITS_DECLARE_ACCESS_KS(DEC_CLS, DEC_TEMPLATE_ARGS)

#define CPIE_EXP_TRAITS_DECLARE_K(DEC_CLS, DEC_TEMPLATE_ARGS)         \
    CPIE_EXP_TRAITS_DECLARE_X(is_const, DEC_CLS, DEC_TEMPLATE_ARGS)   \
    CPIE_EXP_TRAITS_DECLARE_X(is_view, DEC_CLS, DEC_TEMPLATE_ARGS)    \
    CPIE_EXP_TRAITS_DECLARE_X(dimension, DEC_CLS, DEC_TEMPLATE_ARGS)  \
    CPIE_EXP_TRAITS_DECLARE_X(value_type, DEC_CLS, DEC_TEMPLATE_ARGS) \
    CPIE_EXP_TRAITS_DECLARE_X(type_name, DEC_CLS, DEC_TEMPLATE_ARGS)  \
    CPIE_EXP_TRAITS_DECLARE_X(repr, DEC_CLS, DEC_TEMPLATE_ARGS)       \
    CPIE_EXP_TRAITS_DECLARE_ACCESS_K(DEC_CLS, DEC_TEMPLATE_ARGS)

#pragma endregion

#pragma region views defination codes macros
/*-----------------VIEWS DEFINATION TEMPLATE MACROS-----------------*/

#define CPIE_VIEW_TRAITS_DEFINE_IS_CONST(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS) \
    template <DEC_TEMPLATE_ARGS>                                                    \
    struct is_const<DEC_CLS> : std::false_type                                      \
    {                                                                               \
    };                                                                              \
    template <DEC_TEMPLATE_ARGS>                                                    \
    struct is_const<CONST_DEC_CLS> : std::true_type                                 \
    {                                                                               \
    };

#define CPIE_EXP_TRAITS_DEFINE_IS_CONST(DEC_CLS, DEC_TEMPLATE_ARGS) \
    template <DEC_TEMPLATE_ARGS>                                    \
    struct is_const<DEC_CLS> : std::true_type                       \
    {                                                               \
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

#define CPIE_EXP_TRAITS_DEFINE_IS_VIEW(DEC_CLS, DEC_TEMPLATE_ARGS) \
    template <DEC_TEMPLATE_ARGS>                                   \
    struct is_view<DEC_CLS> : std::true_type                       \
    {                                                              \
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

#define CPIE_EXP_TRAITS_DEFINE_DIMENSION(DEC_CLS, DEC_TEMPLATE_ARGS) \
    template <DEC_TEMPLATE_ARGS>                                     \
    struct dimension<DEC_CLS>                                        \
    {                                                                \
        using type = DEC_CLS::shape;                                 \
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

#define CPIE_EXP_TRAITS_DEFINE_VALUE_TYPE(DEC_CLS, DEC_TEMPLATE_ARGS) \
    template <DEC_TEMPLATE_ARGS>                                      \
    struct value_type<DEC_CLS>                                        \
    {                                                                 \
        using type = DEC_CLS::value_type;                             \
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

#define CPIE_EXP_TRAITS_DEFINE_ACCESS_KS(DEC_CLS, DEC_TEMPLATE_ARGS) \
    template <DEC_TEMPLATE_ARGS, t_dimension... K>                   \
    struct access<DEC_CLS, K...>                                     \
    {                                                                \
        static constexpr decltype(auto) get(const DEC_CLS &p)        \
        {                                                            \
            return p.template get<K...>();                           \
        }                                                            \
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

#define CPIE_EXP_TRAITS_DEFINE_ACCESS_K(DEC_CLS, DEC_TEMPLATE_ARGS) \
    template <DEC_TEMPLATE_ARGS, t_dimension K>                     \
    struct access<DEC_CLS, K>                                       \
    {                                                               \
        static constexpr decltype(auto) get(const DEC_CLS &p)       \
        {                                                           \
            return p.template get<K>();                             \
        }                                                           \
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

#define CPIE_EXP_TRAITS_DEFINE_REPR(DEC_CLS, DEC_TEMPLATE_ARGS) \
    template <DEC_TEMPLATE_ARGS>                                \
    struct repr<DEC_CLS>                                        \
    {                                                           \
        constexpr static std::string str(const DEC_CLS &v)      \
        {                                                       \
            return utls::shape_format(v);                       \
        }                                                       \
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

#define CPIE_EXP_TRAITS_DEFINE_TYPE_NAME(DEC_CLS, DEC_TEMPLATE_ARGS, REPR_NAME)              \
    template <DEC_TEMPLATE_ARGS>                                                             \
    struct type_name<DEC_CLS>                                                                \
    {                                                                                        \
        inline constexpr static const std::string name()                                     \
        {                                                                                    \
            const std::string a = type_name<typename DEC_CLS::shape>::name();                \
            const std::string b = ":" + a + type_name<typename DEC_CLS::value_type>::name(); \
            const std::string c = #REPR_NAME + b;                                            \
            return c;                                                                        \
        }                                                                                    \
    };

/*
need 1 more after CPIE_VIEW_TRAITS_DEFINE CPIE_VIEW_TRAITS_DEFINE defines is_const is_view dimension value_type repr
1 is_contiguous
*/
// view traits for access us var template arg K... see CPIE_VIEW_TRAITS_DEFINE_ACCESS_KS
#define CPIE_VIEW_TRAITS_DEFINE_KS(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS, REPR)    \
    CPIE_VIEW_TRAITS_DEFINE_IS_CONST(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)        \
    CPIE_VIEW_TRAITS_DEFINE_IS_VIEW(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)         \
    CPIE_VIEW_TRAITS_DEFINE_DIMENSION(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)       \
    CPIE_VIEW_TRAITS_DEFINE_VALUE_TYPE(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)      \
    CPIE_VIEW_TRAITS_DEFINE_REPR(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)            \
    CPIE_VIEW_TRAITS_DEFINE_TYPE_NAME(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS, REPR) \
    CPIE_VIEW_TRAITS_DEFINE_ACCESS_KS(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)

// view traits for access us var template arg K see CPIE_VIEW_TRAITS_DEFINE_ACCESS_K
#define CPIE_EXP_TRAITS_DEFINE_KS(DEC_CLS, DEC_TEMPLATE_ARGS, REPR)    \
    CPIE_EXP_TRAITS_DEFINE_IS_CONST(DEC_CLS, DEC_TEMPLATE_ARGS)        \
    CPIE_EXP_TRAITS_DEFINE_IS_VIEW(DEC_CLS, DEC_TEMPLATE_ARGS)         \
    CPIE_EXP_TRAITS_DEFINE_DIMENSION(DEC_CLS, DEC_TEMPLATE_ARGS)       \
    CPIE_EXP_TRAITS_DEFINE_VALUE_TYPE(DEC_CLS, DEC_TEMPLATE_ARGS)      \
    CPIE_EXP_TRAITS_DEFINE_REPR(DEC_CLS, DEC_TEMPLATE_ARGS)            \
    CPIE_EXP_TRAITS_DEFINE_TYPE_NAME(DEC_CLS, DEC_TEMPLATE_ARGS, REPR) \
    CPIE_EXP_TRAITS_DEFINE_ACCESS_KS(DEC_CLS, DEC_TEMPLATE_ARGS)

#define CPIE_VIEW_TRAITS_DEFINE_K(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS, REPR)     \
    CPIE_VIEW_TRAITS_DEFINE_IS_CONST(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)        \
    CPIE_VIEW_TRAITS_DEFINE_IS_VIEW(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)         \
    CPIE_VIEW_TRAITS_DEFINE_DIMENSION(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)       \
    CPIE_VIEW_TRAITS_DEFINE_VALUE_TYPE(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)      \
    CPIE_VIEW_TRAITS_DEFINE_REPR(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)            \
    CPIE_VIEW_TRAITS_DEFINE_TYPE_NAME(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS, REPR) \
    CPIE_VIEW_TRAITS_DEFINE_ACCESS_K(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)

#define CPIE_EXP_TRAITS_DEFINE_K(DEC_CLS, DEC_TEMPLATE_ARGS, REPR)     \
    CPIE_EXP_TRAITS_DEFINE_IS_CONST(DEC_CLS, DEC_TEMPLATE_ARGS)        \
    CPIE_EXP_TRAITS_DEFINE_IS_VIEW(DEC_CLS, DEC_TEMPLATE_ARGS)         \
    CPIE_EXP_TRAITS_DEFINE_DIMENSION(DEC_CLS, DEC_TEMPLATE_ARGS)       \
    CPIE_EXP_TRAITS_DEFINE_VALUE_TYPE(DEC_CLS, DEC_TEMPLATE_ARGS)      \
    CPIE_EXP_TRAITS_DEFINE_REPR(DEC_CLS, DEC_TEMPLATE_ARGS)            \
    CPIE_EXP_TRAITS_DEFINE_TYPE_NAME(DEC_CLS, DEC_TEMPLATE_ARGS, REPR) \
    CPIE_EXP_TRAITS_DEFINE_ACCESS_K(DEC_CLS, DEC_TEMPLATE_ARGS)

#pragma endregion

#pragma region universal macro helper functions
/*------------------macro helper functions begin------------------*/

#define CPIE_VIEW_TRAITS_DEFINE_EMPTY
#define CPIE_MACRO_INVOKE(x, ...) x CPIE_VIEW_TRAITS_DEFINE_EMPTY(__VA_ARGS__)

#define CPIE_MACRO_CONCATENATE(x, y) x, y
#define CPIE_MACRO_INVOKE_CPIE_MACRO_CONCATENATE(...) CPIE_MACRO_INVOKE(CPIE_MACRO_CONCATENATE, __VA_ARGS__)

#define CPIE_MACRO_TEMPLATE_ARGS_DEC1(x) typename x
#define CPIE_MACRO_TEMPLATE_ARGS_DEC2(x, y) typename x, CPIE_MACRO_TEMPLATE_ARGS_DEC1(y)
#define CPIE_MACRO_TEMPLATE_ARGS_DEC3(x, y, z) typename x, CPIE_MACRO_TEMPLATE_ARGS_DEC2(y, z)
#define CPIE_MACRO_TEMPLATE_ARGS_DEC4(x, y, z, w) typename x, CPIE_MACRO_TEMPLATE_ARGS_DEC3(y, z, w)
#define CPIE_MACRO_TEMPLATE_NONTYPE_ARGS1(t, x) t x
#define CPIE_MACRO_TEMPLATE_VAR_NONTYPE_ARGS1(t, x) t... x

#define CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_ARGS_DEC1(...) CPIE_MACRO_INVOKE(CPIE_MACRO_TEMPLATE_ARGS_DEC1, __VA_ARGS__)
#define CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_ARGS_DEC2(...) CPIE_MACRO_INVOKE(CPIE_MACRO_TEMPLATE_ARGS_DEC2, __VA_ARGS__)
#define CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_ARGS_DEC3(...) CPIE_MACRO_INVOKE(CPIE_MACRO_TEMPLATE_ARGS_DEC3, __VA_ARGS__)
#define CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_ARGS_DEC4(...) CPIE_MACRO_INVOKE(CPIE_MACRO_TEMPLATE_ARGS_DEC4, __VA_ARGS__)

#define CPIE_MACRO_TEMPLATE_ARGS1(x) x
#define CPIE_MACRO_TEMPLATE_ARGS2(x, y) x, y
#define CPIE_MACRO_TEMPLATE_ARGS3(x, y, z) x, y, z
#define CPIE_MACRO_TEMPLATE_ARGS4(x, y, z, w) x, y, z, w
#define CPIE_MACRO_TEMPLATE_VAR_ARGS1(x) x...

#define CPIE_MACRO_TEMPLATE_CLS1(name, x) name<x>
#define CPIE_MACRO_TEMPLATE_CLS2(name, x, y) name<x, y>
#define CPIE_MACRO_TEMPLATE_CLS3(name, x, y, z) name<x, y, z>
#define CPIE_MACRO_TEMPLATE_CLS4(name, x, y, z, w) name<x, y, z, w>

#define CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS1(...) CPIE_MACRO_INVOKE(CPIE_MACRO_TEMPLATE_CLS1, __VA_ARGS__)
#define CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS2(...) CPIE_MACRO_INVOKE(CPIE_MACRO_TEMPLATE_CLS2, __VA_ARGS__)
#define CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS3(...) CPIE_MACRO_INVOKE(CPIE_MACRO_TEMPLATE_CLS3, __VA_ARGS__)
#define CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS4(...) CPIE_MACRO_INVOKE(CPIE_MACRO_TEMPLATE_CLS4, __VA_ARGS__)

#define CPIE_MACRO_TEMPLATE_CONST_CLS1(name, x) const_##name<x>
#define CPIE_MACRO_TEMPLATE_CONST_CLS2(name, x, y) const_##name<x, y>
#define CPIE_MACRO_TEMPLATE_CONST_CLS3(name, x, y, z) const_##name<x, y, z>
#define CPIE_MACRO_TEMPLATE_CONST_CLS4(name, x, y, z, w) const_##name<x, y, z, w>

#define CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CONST_CLS1(...) CPIE_MACRO_INVOKE(CPIE_MACRO_TEMPLATE_CONST_CLS1, __VA_ARGS__)
#define CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CONST_CLS2(...) CPIE_MACRO_INVOKE(CPIE_MACRO_TEMPLATE_CONST_CLS2, __VA_ARGS__)
#define CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CONST_CLS3(...) CPIE_MACRO_INVOKE(CPIE_MACRO_TEMPLATE_CONST_CLS3, __VA_ARGS__)
#define CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CONST_CLS4(...) CPIE_MACRO_INVOKE(CPIE_MACRO_TEMPLATE_CONST_CLS4, __VA_ARGS__)

/*------------------macro helper functions end------------------*/
#pragma endregion

#pragma region views defination macros funxtions
/* for view traits defination*/
#define CPIE_VIEW_TRAITS_DEFINE_KS_T1(name, x, repr) CPIE_VIEW_TRAITS_DEFINE_KS(CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS1(name, x), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CONST_CLS1(name, x), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_ARGS_DEC1(x), repr)
#define CPIE_VIEW_TRAITS_DEFINE_KS_T2(name, x, y, repr) CPIE_VIEW_TRAITS_DEFINE_KS(CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS2(name, x, y), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CONST_CLS2(name, x, y), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_ARGS_DEC2(x, y), repr)
#define CPIE_VIEW_TRAITS_DEFINE_KS_T3(name, x, y, z, repr) CPIE_VIEW_TRAITS_DEFINE_KS(CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS3(name, x, y, z), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CONST_CLS3(name, x, y, z), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_ARGS_DEC3(x, y, z), repr)
#define CPIE_VIEW_TRAITS_DEFINE_KS_T4(name, x, y, z, w, repr) CPIE_VIEW_TRAITS_DEFINE_KS(CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS4(name, x, y, z, w), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CONST_CLS4(name, x, y, z, w), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_ARGS_DEC4(x, y, z, w), repr)

#define CPIE_VIEW_TRAITS_DEFINE_K_T1(name, x, repr) CPIE_VIEW_TRAITS_DEFINE_K(CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS1(name, x), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CONST_CLS1(name, x), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_ARGS_DEC1(x), repr)
#define CPIE_VIEW_TRAITS_DEFINE_K_T2(name, x, y, repr) CPIE_VIEW_TRAITS_DEFINE_K(CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS2(name, x, y), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CONST_CLS2(name, x, y), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_ARGS_DEC2(x, y), repr)
#define CPIE_VIEW_TRAITS_DEFINE_K_T3(name, x, y, z, repr) CPIE_VIEW_TRAITS_DEFINE_K(CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS3(name, x, y, z), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CONST_CLS3(name, x, y, z), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_ARGS_DEC3(x, y, z), repr)
#define CPIE_VIEW_TRAITS_DEFINE_K_T4(name, x, y, z, w, repr) CPIE_VIEW_TRAITS_DEFINE_K(CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS4(name, x, y, z, w), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CONST_CLS4(name, x, y, z, w), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_ARGS_DEC4(x, y, z, w), repr)
/* for expression traits defination*/
#define CPIE_EXP_TRAITS_DEFINE_KS_T1(name, x, repr) CPIE_EXP_TRAITS_DEFINE_KS(CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS1(name, x), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_ARGS_DEC1(x), repr)
#define CPIE_EXP_TRAITS_DEFINE_KS_T2(name, x, y, repr) CPIE_EXP_TRAITS_DEFINE_KS(CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS2(name, x, y), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_ARGS_DEC2(x, y), repr)
#define CPIE_EXP_TRAITS_DEFINE_KS_T3(name, x, y, z, repr) CPIE_EXP_TRAITS_DEFINE_KS(CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS3(name, x, y, z), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_ARGS_DEC3(x, y, z), repr)
#define CPIE_EXP_TRAITS_DEFINE_KS_T4(name, x, y, z, w, repr) CPIE_EXP_TRAITS_DEFINE_KS(CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS4(name, x, y, z, w), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_ARGS_DEC4(x, y, z, w), repr)

#define CPIE_EXP_TRAITS_DEFINE_K_T1(name, x, repr) CPIE_EXP_TRAITS_DEFINE_K(CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS1(name, x), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_ARGS_DEC1(x), repr)
#define CPIE_EXP_TRAITS_DEFINE_K_T2(name, x, y, repr) CPIE_EXP_TRAITS_DEFINE_K(CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS2(name, x, y), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_ARGS_DEC2(x, y), repr)
#define CPIE_EXP_TRAITS_DEFINE_K_T3(name, x, y, z, repr) CPIE_EXP_TRAITS_DEFINE_K(CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS3(name, x, y, z), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_ARGS_DEC3(x, y, z), repr)
#define CPIE_EXP_TRAITS_DEFINE_K_T4(name, x, y, z, w, repr) CPIE_EXP_TRAITS_DEFINE_K(CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS4(name, x, y, z, w), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_ARGS_DEC4(x, y, z, w), repr)

/*-----------------EXAMPLES-----------------*/
// CPIE_TEMPLATE_DEFINE_KS_T2(view, T, Axis,rname)
// CPIE_TEMPLATE_DEFINE_K_T2(view, T, Axis,rname)
// CPIE_EXP_TRAITS_DEFINE_KS_T2(view, T, Axis, rname)
// CPIE_EXP_TRAITS_DEFINE_K_T2(view, T, Axis, rname)

// CPIE_VIEW_TRAITS_DEFINE_KS(
//     CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS2(view, CPIE_MACRO_TEMPLATE_ARGS1(T), CPIE_MACRO_TEMPLATE_VAR_ARGS1(Axis)),
//     CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CONST_CLS2(view, CPIE_MACRO_TEMPLATE_ARGS1(T), CPIE_MACRO_TEMPLATE_VAR_ARGS1(Axis)),
//     CPIE_MACRO_INVOKE_CPIE_MACRO_CONCATENATE(CPIE_MACRO_TEMPLATE_ARGS_DEC1(T), CPIE_MACRO_TEMPLATE_VAR_NONTYPE_ARGS1(size_t, Axis)),
//     rname)
#pragma endregion

#define CPIE_VIEW_TRAITS_DECLARE_KS_T1(name, x) CPIE_VIEW_TRAITS_DECLARE_KS(CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS1(name, x), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CONST_CLS1(name, x), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_ARGS_DEC1(x))
#define CPIE_VIEW_TRAITS_DECLARE_KS_T2(name, x, y) CPIE_VIEW_TRAITS_DECLARE_KS(CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS2(name, x, y), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CONST_CLS2(name, x, y), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_ARGS_DEC2(x, y))
#define CPIE_VIEW_TRAITS_DECLARE_KS_T3(name, x, y, z) CPIE_VIEW_TRAITS_DECLARE_KS(CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS3(name, x, y, z), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CONST_CLS3(name, x, y, z), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_ARGS_DEC3(x, y, z))
#define CPIE_VIEW_TRAITS_DECLARE_KS_T4(name, x, y, z, w) CPIE_VIEW_TRAITS_DECLARE_KS(CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS4(name, x, y, z, w), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CONST_CLS4(name, x, y, z, w), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_ARGS_DEC4(x, y, z, w))

#define CPIE_VIEW_TRAITS_DECLARE_K_T1(name, x) CPIE_VIEW_TRAITS_DECLARE_K(CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS1(name, x), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CONST_CLS1(name, x), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_ARGS_DEC1(x))
#define CPIE_VIEW_TRAITS_DECLARE_K_T2(name, x, y) CPIE_VIEW_TRAITS_DECLARE_K(CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS2(name, x, y), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CONST_CLS2(name, x, y), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_ARGS_DEC2(x, y))
#define CPIE_VIEW_TRAITS_DECLARE_K_T3(name, x, y, z) CPIE_VIEW_TRAITS_DECLARE_K(CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS3(name, x, y, z), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CONST_CLS3(name, x, y, z), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_ARGS_DEC3(x, y, z))
#define CPIE_VIEW_TRAITS_DECLARE_K_T4(name, x, y, z, w) CPIE_VIEW_TRAITS_DECLARE_K(CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS4(name, x, y, z, w), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CONST_CLS4(name, x, y, z, w), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_ARGS_DEC4(x, y, z, w))

#define CPIE_EXP_TRAITS_DECLARE_KS_T1(name, x) CPIE_EXP_TRAITS_DECLARE_KS(CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS1(name, x), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_ARGS_DEC1(x))
#define CPIE_EXP_TRAITS_DECLARE_KS_T2(name, x, y) CPIE_EXP_TRAITS_DECLARE_KS(CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS2(name, x, y), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_ARGS_DEC2(x, y))
#define CPIE_EXP_TRAITS_DECLARE_KS_T3(name, x, y, z) CPIE_EXP_TRAITS_DECLARE_KS(CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS3(name, x, y, z), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_ARGS_DEC3(x, y, z))
#define CPIE_EXP_TRAITS_DECLARE_KS_T4(name, x, y, z, w) CPIE_EXP_TRAITS_DECLARE_KS(CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS4(name, x, y, z, w), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_ARGS_DEC4(x, y, z, w))

#define CPIE_EXP_TRAITS_DECLARE_K_T1(name, x) CPIE_EXP_TRAITS_DECLARE_K(CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS1(name, x), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_ARGS_DEC1(x))
#define CPIE_EXP_TRAITS_DECLARE_K_T2(name, x, y) CPIE_EXP_TRAITS_DECLARE_K(CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS2(name, x, y), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_ARGS_DEC2(x, y))
#define CPIE_EXP_TRAITS_DECLARE_K_T3(name, x, y, z) CPIE_EXP_TRAITS_DECLARE_K(CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS3(name, x, y, z), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_ARGS_DEC3(x, y, z))
#define CPIE_EXP_TRAITS_DECLARE_K_T4(name, x, y, z, w) CPIE_EXP_TRAITS_DECLARE_K(CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS4(name, x, y, z, w), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_ARGS_DEC4(x, y, z, w))

/*-----------------EXAMPLES-----------------*/
// CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS2(name, x, y)
// CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CONST_CLS2(name, x, y)
// CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_ARGS_DEC2(x, y)
// CPIE_VIEW_TRAITS_DECLARE_KS(CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS2(name, x, y), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CONST_CLS2(name, x, y), CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_ARGS_DEC2(x, y))
// CPIE_VIEW_TRAITS_DECLARE_KS_T2(view, T, Axis)
// CPIE_TEMPLATE_DEFINE_K_2(view, T, Axis,rname)
// CPIE_EXP_TRAITS_DEFINE_KS_T2(view, T, Axis, rname)
// CPIE_EXP_TRAITS_DEFINE_K_T2(view, T, Axis, rname)
#endif