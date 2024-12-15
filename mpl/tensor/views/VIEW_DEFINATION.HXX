#ifndef CPIE_MPL_TENSOR_VIEWS_VIEW_DEFINATION_HXX
#define CPIE_MPL_TENSOR_VIEWS_VIEW_DEFINATION_HXX

#include "mpl/MACRO.HXX"
#include "mpl/tensor/TENSOR_DECLARE.HXX"

#pragma region views defination codes macros
/*-----------------VIEWS DEFINATION TEMPLATE MACROS-----------------*/
#define CPIE_VIEW_CLS_CONSTRUCTOR_DEFINE_T1(x, TARG, REF)                                                                 \
    constexpr explicit x(TARG &v) : REF{v}                                                                                \
    {                                                                                                                     \
    }                                                                                                                     \
    constexpr explicit x(TARG &&v) : REF{v}                                                                               \
    {                                                                                                                     \
        static_assert(concepts::PieViewMoveConstructible<TARG>, "construct view from temporary. check your expression."); \
    }

#define CPIE_VIEW_CLS_CONSTRUCTOR_DEFINE_T2(x, TARG0, TARG1, REF0, REF1)                                                                                                    \
    constexpr explicit x(TARG0 &v0, TARG1 &v1) : REF0{v0}, REF1{v1}                                                                                                         \
    {                                                                                                                                                                       \
    }                                                                                                                                                                       \
    constexpr explicit x(TARG0 &v0, TARG1 &&v1) : REF0{v0}, REF1{v1}                                                                                                        \
    {                                                                                                                                                                       \
        static_assert(concepts::PieViewMoveConstructible<TARG1>, "construct view from temporary (2nd arg). check your expression.");                                        \
    }                                                                                                                                                                       \
    constexpr explicit x(TARG0 &&v0, TARG1 &v1) : REF0{v0}, REF1{v1}                                                                                                        \
    {                                                                                                                                                                       \
        static_assert(concepts::PieViewMoveConstructible<TARG0>, "construct view from temporary (1st arg). check your expression.");                                        \
    }                                                                                                                                                                       \
    constexpr explicit x(TARG0 &&v0, TARG1 &&v1) : REF0{v0}, REF1{v1}                                                                                                       \
    {                                                                                                                                                                       \
        static_assert((concepts::PieViewMoveConstructible<TARG0>) || (concepts::PieViewMoveConstructible<TARG1>), "construct view from temporary. check your expression."); \
    }

#define CPIE_VIEW_CONST_CLS_CONSTRUCTOR_DEFINE_T1(x, TARG, REF)      \
    constexpr explicit const_##x(const TARG &v) : REF{v}             \
    {                                                                \
    }                                                                \
    constexpr explicit const_##x(TARG &&v) : REF{std::forward<T>(v)} \
    {                                                                \
    }

#define CPIE_VIEW_CONST_CLS_CONSTRUCTOR_DEFINE_T2(x, TARG0, TARG1, REF)                                          \
    constexpr explicit const_##x(const TARG0 &v0, const TARG1 &v1) : REF{v0, v1}                                 \
    {                                                                                                            \
    }                                                                                                            \
    constexpr explicit const_##x(const TARG0 &v0, TARG1 &&v1) : REF{v0, std::forward<TARG1>(v1)}                 \
    {                                                                                                            \
    }                                                                                                            \
    constexpr explicit const_##x(TARG0 &&v0, const TARG1 &v1) : REF{std::forward<TARG0>(v0), v1}                 \
    {                                                                                                            \
    }                                                                                                            \
    constexpr explicit const_##x(TARG0 &&v0, TARG1 &&v1) : REF{std::forward<TARG0>(v0), std::forward<TARG1>(v1)} \
    {                                                                                                            \
    }

#define CPIE_VIEW_CONST_CLS_GET_K_DEFINE(x) \
    CPIE_TENSOR_K_GET_SET_TEMPLATE_DECLARE  \
    constexpr value_type get() const        \
    {                                       \
        return x.template get<K>();         \
    }

#define CPIE_VIEW_CONST_CLS_GET_KS_DEFINE(x) \
    CPIE_TENSOR_KS_GET_SET_TEMPLATE_DECLARE  \
    constexpr value_type get() const         \
    {                                        \
        return x.template get<K...>();       \
    }

#define CPIE_VIEW_CONST_CLS_GET_DEFINE(x) \
    CPIE_VIEW_CONST_CLS_GET_K_DEFINE(x)   \
    CPIE_VIEW_CONST_CLS_GET_KS_DEFINE(x)

#define CPIE_VIEW_TRAITS_DEFINE_IS_TENSOR_LIKE(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS) \
    template <DEC_TEMPLATE_ARGS>                                                          \
    struct is_tensor_like<DEC_CLS> : std::true_type                                       \
    {                                                                                     \
    };                                                                                    \
    template <DEC_TEMPLATE_ARGS>                                                          \
    struct is_tensor_like<CONST_DEC_CLS> : std::true_type                                 \
    {                                                                                     \
    };

#define CPIE_EXP_TRAITS_DEFINE_IS_TENSOR_LIKE(DEC_CLS, DEC_TEMPLATE_ARGS) \
    template <DEC_TEMPLATE_ARGS>                                          \
    struct is_tensor_like<DEC_CLS> : std::true_type                       \
    {                                                                     \
    };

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

#define CPIE_EXP_TRAITS_DEFINE_IS_CONTIGUOUS(DEC_CLS, DEC_TEMPLATE_ARGS) \
    template <DEC_TEMPLATE_ARGS>                                         \
    struct is_contiguous<DEC_CLS> : std::false_type                      \
    {                                                                    \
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
        using type = CONST_DEC_CLS::shape;                                           \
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

#define CPIE_VIEW_TRAITS_DEFINE_TRACE(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS) \
    template <DEC_TEMPLATE_ARGS>                                                 \
    struct trace<DEC_CLS>                                                        \
    {                                                                            \
        using type = T;                                                          \
    };                                                                           \
    template <DEC_TEMPLATE_ARGS>                                                 \
    struct trace<CONST_DEC_CLS>                                                  \
    {                                                                            \
        using type = T;                                                          \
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
            return "v_" + c;                                                                       \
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
            return "x_" + c;                                                                       \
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
            return "x_" + c;                                                                 \
        }                                                                                    \
    };

/*
need 1 more after CPIE_VIEW_TRAITS_DEFINE CPIE_VIEW_TRAITS_DEFINE defines is_const is_view dimension value_type repr
1 is_contiguous
*/
// view traits for access us var template arg K... see CPIE_VIEW_TRAITS_DEFINE_ACCESS_KS
#define CPIE_VIEW_TRAITS_DEFINE_KS(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS, REPR)    \
    CPIE_VIEW_TRAITS_DEFINE_IS_TENSOR_LIKE(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)  \
    CPIE_VIEW_TRAITS_DEFINE_IS_CONST(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)        \
    CPIE_VIEW_TRAITS_DEFINE_IS_VIEW(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)         \
    CPIE_VIEW_TRAITS_DEFINE_DIMENSION(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)       \
    CPIE_VIEW_TRAITS_DEFINE_VALUE_TYPE(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)      \
    CPIE_VIEW_TRAITS_DEFINE_REPR(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)            \
    CPIE_VIEW_TRAITS_DEFINE_TRACE(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)           \
    CPIE_VIEW_TRAITS_DEFINE_TYPE_NAME(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS, REPR) \
    CPIE_VIEW_TRAITS_DEFINE_ACCESS_KS(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)       \
    CPIE_VIEW_TRAITS_DEFINE_ACCESS_K(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)

// view traits for access us var template arg K see CPIE_VIEW_TRAITS_DEFINE_ACCESS_K
#define CPIE_EXP_TRAITS_DEFINE_KS(DEC_CLS, DEC_TEMPLATE_ARGS, REPR)    \
    CPIE_EXP_TRAITS_DEFINE_IS_TENSOR_LIKE(DEC_CLS, DEC_TEMPLATE_ARGS)  \
    CPIE_EXP_TRAITS_DEFINE_IS_CONST(DEC_CLS, DEC_TEMPLATE_ARGS)        \
    CPIE_EXP_TRAITS_DEFINE_IS_CONTIGUOUS(DEC_CLS, DEC_TEMPLATE_ARGS)   \
    CPIE_EXP_TRAITS_DEFINE_IS_VIEW(DEC_CLS, DEC_TEMPLATE_ARGS)         \
    CPIE_EXP_TRAITS_DEFINE_DIMENSION(DEC_CLS, DEC_TEMPLATE_ARGS)       \
    CPIE_EXP_TRAITS_DEFINE_VALUE_TYPE(DEC_CLS, DEC_TEMPLATE_ARGS)      \
    CPIE_EXP_TRAITS_DEFINE_REPR(DEC_CLS, DEC_TEMPLATE_ARGS)            \
    CPIE_EXP_TRAITS_DEFINE_TYPE_NAME(DEC_CLS, DEC_TEMPLATE_ARGS, REPR) \
    CPIE_EXP_TRAITS_DEFINE_ACCESS_KS(DEC_CLS, DEC_TEMPLATE_ARGS)       \
    CPIE_EXP_TRAITS_DEFINE_ACCESS_K(DEC_CLS, DEC_TEMPLATE_ARGS)

#define CPIE_VIEW_TRAITS_DEFINE_K(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS, REPR)     \
    CPIE_VIEW_TRAITS_DEFINE_IS_TENSOR_LIKE(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)  \
    CPIE_VIEW_TRAITS_DEFINE_IS_CONST(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)        \
    CPIE_VIEW_TRAITS_DEFINE_IS_VIEW(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)         \
    CPIE_VIEW_TRAITS_DEFINE_DIMENSION(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)       \
    CPIE_VIEW_TRAITS_DEFINE_VALUE_TYPE(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)      \
    CPIE_VIEW_TRAITS_DEFINE_REPR(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)            \
    CPIE_VIEW_TRAITS_DEFINE_TRACE(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)           \
    CPIE_VIEW_TRAITS_DEFINE_TYPE_NAME(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS, REPR) \
    CPIE_VIEW_TRAITS_DEFINE_ACCESS_K(DEC_CLS, CONST_DEC_CLS, DEC_TEMPLATE_ARGS)

#define CPIE_EXP_TRAITS_DEFINE_K(DEC_CLS, DEC_TEMPLATE_ARGS, REPR)     \
    CPIE_EXP_TRAITS_DEFINE_IS_TENSOR_LIKE(DEC_CLS, DEC_TEMPLATE_ARGS)  \
    CPIE_EXP_TRAITS_DEFINE_IS_CONST(DEC_CLS, DEC_TEMPLATE_ARGS)        \
    CPIE_EXP_TRAITS_DEFINE_IS_CONTIGUOUS(DEC_CLS, DEC_TEMPLATE_ARGS)   \
    CPIE_EXP_TRAITS_DEFINE_IS_VIEW(DEC_CLS, DEC_TEMPLATE_ARGS)         \
    CPIE_EXP_TRAITS_DEFINE_DIMENSION(DEC_CLS, DEC_TEMPLATE_ARGS)       \
    CPIE_EXP_TRAITS_DEFINE_VALUE_TYPE(DEC_CLS, DEC_TEMPLATE_ARGS)      \
    CPIE_EXP_TRAITS_DEFINE_REPR(DEC_CLS, DEC_TEMPLATE_ARGS)            \
    CPIE_EXP_TRAITS_DEFINE_TYPE_NAME(DEC_CLS, DEC_TEMPLATE_ARGS, REPR) \
    CPIE_EXP_TRAITS_DEFINE_ACCESS_K(DEC_CLS, DEC_TEMPLATE_ARGS)

#pragma endregion

#pragma region universal macro helper functions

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

#pragma endregion

#endif