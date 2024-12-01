#ifndef CPI_MPL_OPERATION_EXP_FUNCTION_HXX
#define CPI_MPL_OPERATION_EXP_FUNCTION_HXX

#include "mpl/OPERATOR_PIPES.HXX"

#pragma region unary
#define CPIE_EXP_FUNCTION_DEC_UNARY_FUNCTION(x) \
    _NODISCARD inline constexpr concepts::PieExp auto x_##x(concepts::PieTensorLikeRef auto &&arg);

#define CPIE_EXP_FUNCTION_DEF_UNARY_FUNCTION(x)                                  \
    constexpr concepts::PieExp auto x_##x(concepts::PieTensorLikeRef auto &&arg) \
    {                                                                            \
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)       \
        {                                                                        \
            return x_unary(static_cast<decltype(arg)>(arg), std::x##f);          \
        }                                                                        \
        else                                                                     \
        {                                                                        \
            return x_unary(static_cast<decltype(arg)>(arg), std::x##l);          \
        }                                                                        \
    }

#define CPIE_EXP_FUNCTION_DEF_UNARY_FUNC_T(x, FUNC_T)                            \
    constexpr concepts::PieExp auto x_##x(concepts::PieTensorLikeRef auto &&arg) \
    {                                                                            \
        return x_unary<FUNC_T>(static_cast<decltype(arg)>(arg));                 \
    }

#define CPIE_EXP_FUNCTION_DEF_UNARY_FUNC(x, FUNC)                                \
    constexpr concepts::PieExp auto x_##x(concepts::PieTensorLikeRef auto &&arg) \
    {                                                                            \
        return x_unary(static_cast<decltype(arg)>(arg), FUNC);                   \
    }

#define CPIE_EXP_FUNCTION_DEC_UNARY_FUNCTION_I(x) \
    inline constexpr concepts::PieTensorLikeRef auto &i_##x(concepts::PieTensorLikeRef auto &&arg);

#define CPIE_EXP_FUNCTION_DEF_UNARY_FUNCTION_I(x)                                                  \
    inline constexpr concepts::PieTensorLikeRef auto &i_##x(concepts::PieTensorLikeRef auto &&arg) \
    {                                                                                              \
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)                         \
        {                                                                                          \
            alg::inplace_element_wise_op(static_cast<decltype(arg)>(arg), std::x##f);              \
        }                                                                                          \
        else                                                                                       \
        {                                                                                          \
            alg::inplace_element_wise_op(static_cast<decltype(arg)>(arg), std::x##l);              \
        }                                                                                          \
        return arg;                                                                                \
    }

#define CPIE_EXP_FUNCTION_DEF_UNARY_FUNC_T_I(x, FUNC_T)                                            \
    inline constexpr concepts::PieTensorLikeRef auto &i_##x(concepts::PieTensorLikeRef auto &&arg) \
    {                                                                                              \
        alg::inplace_element_wise_op<FUNC_T>(static_cast<decltype(arg)>(arg));                     \
        return arg;                                                                                \
    }

#define CPIE_EXP_FUNCTION_DEF_UNARY_FUNC_I(x, FUNC)                                                \
    inline constexpr concepts::PieTensorLikeRef auto &i_##x(concepts::PieTensorLikeRef auto &&arg) \
    {                                                                                              \
        alg::inplace_element_wise_op(static_cast<decltype(arg)>(arg), FUNC);                       \
        return arg;                                                                                \
    }

#define CPIE_EXP_FUNCTION_DEC_UNARY_FUNCTION_IM(x) \
    inline constexpr concepts::PieTensorLikeRef auto &i_##x##_m(concepts::PieTensorLikeRef auto &&arg, concepts::PieMaskRef auto &&mask);

#define CPIE_EXP_FUNCTION_DEF_UNARY_FUNCTION_IM(x)                                                                                       \
    inline constexpr concepts::PieTensorLikeRef auto &i_##x##_m(concepts::PieTensorLikeRef auto &&arg, concepts::PieMaskRef auto &&mask) \
    {                                                                                                                                    \
        if constexpr (concepts::PieSinglePre<value_type_t<decltype(arg)>>)                                                               \
        {                                                                                                                                \
            alg::inplace_element_wise_mop(static_cast<decltype(arg)>(arg), static_cast<decltype(mask)>(mask), std::x##f);                \
        }                                                                                                                                \
        else                                                                                                                             \
        {                                                                                                                                \
            alg::inplace_element_wise_mop(static_cast<decltype(arg)>(arg), static_cast<decltype(mask)>(mask), std::x##l);                \
        }                                                                                                                                \
        return arg;                                                                                                                      \
    }

#define CPIE_EXP_FUNCTION_DEF_UNARY_FUNC_T_IM(x, FUNC_T)                                                                                 \
    inline constexpr concepts::PieTensorLikeRef auto &i_##x##_m(concepts::PieTensorLikeRef auto &&arg, concepts::PieMaskRef auto &&mask) \
    {                                                                                                                                    \
        alg::inplace_element_wise_mop<FUNC_T>(static_cast<decltype(arg)>(arg), static_cast<decltype(mask)>(mask));                       \
        return arg;                                                                                                                      \
    }

#define CPIE_EXP_FUNCTION_DEF_UNARY_FUNC_IM(x, FUNC)                                                                                     \
    inline constexpr concepts::PieTensorLikeRef auto &i_##x##_m(concepts::PieTensorLikeRef auto &&arg, concepts::PieMaskRef auto &&mask) \
    {                                                                                                                                    \
        alg::inplace_element_wise_mop(static_cast<decltype(arg)>(arg), static_cast<decltype(mask)>(mask), FUNC);                         \
        return arg;                                                                                                                      \
    }

#define CPIE_EXP_FUNCTION_DEC_UNARY_PIPE(x)        \
    namespace operators::pipes                     \
    {                                              \
        CPIE_MPL_PIPES_DEC(x_##x)                  \
        CPIE_MPL_PIPES_DEC_INPLACE(i_##x)          \
        CPIE_MPL_PIPES_DEC_INPLACE_MASK(i_##x##_m) \
    }

#define CPIE_EXP_FUNCTION_DEF_UNARY_PIPE(x)        \
    namespace operators::pipes                     \
    {                                              \
        CPIE_MPL_PIPES_DEF(x_##x)                  \
        CPIE_MPL_PIPES_DEF_INPLACE(i_##x)          \
        CPIE_MPL_PIPES_DEF_INPLACE_MASK(i_##x##_m) \
    }

#define CPIE_EXP_FUNCTION_DEC_UNARY(x)         \
    CPIE_EXP_FUNCTION_DEC_UNARY_FUNCTION(x)    \
    CPIE_EXP_FUNCTION_DEC_UNARY_FUNCTION_I(x)  \
    CPIE_EXP_FUNCTION_DEC_UNARY_FUNCTION_IM(x) \
    CPIE_EXP_FUNCTION_DEC_UNARY_PIPE(x)

#define CPIE_EXP_FUNCTION_DEF_UNARY(x)         \
    CPIE_EXP_FUNCTION_DEF_UNARY_FUNCTION(x)    \
    CPIE_EXP_FUNCTION_DEF_UNARY_FUNCTION_I(x)  \
    CPIE_EXP_FUNCTION_DEF_UNARY_FUNCTION_IM(x) \
    CPIE_EXP_FUNCTION_DEF_UNARY_PIPE(x)

#define CPIE_EXP_FUNCTION_DEF_UNARY_T(x, FUNT_T)     \
    CPIE_EXP_FUNCTION_DEF_UNARY_FUNC_T(x, FUNT_T)    \
    CPIE_EXP_FUNCTION_DEF_UNARY_FUNC_T_I(x, FUNT_T)  \
    CPIE_EXP_FUNCTION_DEF_UNARY_FUNC_T_IM(x, FUNT_T) \
    CPIE_EXP_FUNCTION_DEF_UNARY_PIPE(x)

#define CPIE_EXP_FUNCTION_DEF_UNARY_F(x, FUNC)   \
    CPIE_EXP_FUNCTION_DEF_UNARY_FUNC(x, FUNC)    \
    CPIE_EXP_FUNCTION_DEF_UNARY_FUNC_I(x, FUNC)  \
    CPIE_EXP_FUNCTION_DEF_UNARY_FUNC_IM(x, FUNC) \
    CPIE_EXP_FUNCTION_DEF_UNARY_PIPE(x)

#pragma endregion

#pragma region binary
#define CPIE_EXP_FUNCTION_DEC_BINARY_FUNCTION(x) \
    _NODISCARD inline constexpr concepts::PieExp auto x_##x(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs);

#define CPIE_EXP_FUNCTION_DEF_BINARY_FUNCTION(x)                                                                               \
    inline constexpr concepts::PieExp auto x_##x(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs) \
    {                                                                                                                          \
        if constexpr (concepts::PieSinglePre<std::common_type_t<value_type_t<decltype(lhs)>, value_type_t<decltype(rhs)>>>)    \
        {                                                                                                                      \
            return x_binary(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs), std::x##f);                      \
        }                                                                                                                      \
        else                                                                                                                   \
        {                                                                                                                      \
            return x_binary(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs), std::x##l);                      \
        }                                                                                                                      \
    }

#define CPIE_EXP_FUNCTION_DEF_BINARY_FUNC_T(x, FUNC_T)                                                                         \
    inline constexpr concepts::PieExp auto x_##x(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs) \
    {                                                                                                                          \
        return x_binary<FUNC_T>(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));                             \
    }

#define CPIE_EXP_FUNCTION_DEF_BINARY_FUNC(x, FUNC)                                                                             \
    inline constexpr concepts::PieExp auto x_##x(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs) \
    {                                                                                                                          \
        return x_binary(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs), FUNC);                               \
    }

#define CPIE_EXP_FUNCTION_DEC_BINARY_FUNCTION_I(x) \
    inline constexpr concepts::PieTensorLikeRef auto &i_##x(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs);

#define CPIE_EXP_FUNCTION_DEF_BINARY_FUNCTION_I(x)                                                                                        \
    inline constexpr concepts::PieTensorLikeRef auto &i_##x(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs) \
    {                                                                                                                                     \
        if constexpr (concepts::PieSinglePre<std::common_type_t<value_type_t<decltype(lhs)>, value_type_t<decltype(rhs)>>>)               \
        {                                                                                                                                 \
            alg::inplace_shape_broadcasting_op(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs), std::x##f);              \
        }                                                                                                                                 \
        else                                                                                                                              \
        {                                                                                                                                 \
            alg::inplace_shape_broadcasting_op(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs), std::x##l);              \
        }                                                                                                                                 \
        return lhs;                                                                                                                       \
    }

#define CPIE_EXP_FUNCTION_DEF_BINARY_FUNC_T_I(x, FUNC_T)                                                                                  \
    inline constexpr concepts::PieTensorLikeRef auto &i_##x(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs) \
    {                                                                                                                                     \
        alg::inplace_shape_broadcasting_op<FUNC_T>(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));                     \
        return lhs;                                                                                                                       \
    }

#define CPIE_EXP_FUNCTION_DEF_BINARY_FUNC_I(x, FUNC)                                                                                      \
    inline constexpr concepts::PieTensorLikeRef auto &i_##x(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs) \
    {                                                                                                                                     \
        alg::inplace_shape_broadcasting_op(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs), FUNC);                       \
        return lhs;                                                                                                                       \
    }

#define CPIE_EXP_FUNCTION_DEC_BINARY_FUNCTION_IM(x) \
    inline constexpr concepts::PieTensorLikeRef auto &i_##x##_m(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs, concepts::PieMask auto &&mask);

#define CPIE_EXP_FUNCTION_DEF_BINARY_FUNCTION_IM(x)                                                                                                                      \
    inline constexpr concepts::PieTensorLikeRef auto &i_##x(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs, concepts::PieMask auto &&mask) \
    {                                                                                                                                                                    \
        if constexpr (concepts::PieSinglePre<std::common_type_t<value_type_t<decltype(lhs)>, value_type_t<decltype(rhs)>>>)                                              \
        {                                                                                                                                                                \
            alg::inplace_shape_broadcasting_mop(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs), static_cast<decltype(mask)>(mask), std::x##f);         \
        }                                                                                                                                                                \
        else                                                                                                                                                             \
        {                                                                                                                                                                \
            alg::inplace_shape_broadcasting_mop(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs), static_cast<decltype(mask)>(mask), std::x##l);         \
        }                                                                                                                                                                \
        return lhs;                                                                                                                                                      \
    }

#define CPIE_EXP_FUNCTION_DEF_BINARY_FUNC_T_IM(x, FUNC_T)                                                                                                                    \
    inline constexpr concepts::PieTensorLikeRef auto &i_##x##_m(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs, concepts::PieMask auto &&mask) \
    {                                                                                                                                                                        \
        alg::inplace_shape_broadcasting_mop<FUNC_T>(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs), static_cast<decltype(mask)>(mask));                    \
        return lhs;                                                                                                                                                          \
    }

#define CPIE_EXP_FUNCTION_DEF_BINARY_FUNC_IM(x, FUNC)                                                                                                                        \
    inline constexpr concepts::PieTensorLikeRef auto &i_##x##_m(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs, concepts::PieMask auto &&mask) \
    {                                                                                                                                                                        \
        alg::inplace_shape_broadcasting_mop(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs), static_cast<decltype(mask)>(mask), FUNC);                      \
        return lhs;                                                                                                                                                          \
    }

#define CPIE_EXP_FUNCTION_DEC_BINARY_PIPE(x)              \
    namespace operators::pipes                            \
    {                                                     \
        CPIE_MPL_PIPES_BINARY_DEC(x_##x)                  \
        CPIE_MPL_PIPES_BINARY_DEC_INPLACE(i_##x)          \
        CPIE_MPL_PIPES_BINARY_DEC_INPLACE_MASK(i_##x##_m) \
    }

#define CPIE_EXP_FUNCTION_DEF_BINARY_PIPE(x)              \
    namespace operators::pipes                            \
    {                                                     \
        CPIE_MPL_PIPES_BINARY_DEF(x_##x)                  \
        CPIE_MPL_PIPES_BINARY_DEF_INPLACE(i_##x)          \
        CPIE_MPL_PIPES_BINARY_DEF_INPLACE_MASK(i_##x##_m) \
    }

#define CPIE_EXP_FUNCTION_DEC_BINARY(x)         \
    CPIE_EXP_FUNCTION_DEC_BINARY_FUNCTION(x)    \
    CPIE_EXP_FUNCTION_DEC_BINARY_FUNCTION_I(x)  \
    CPIE_EXP_FUNCTION_DEC_BINARY_FUNCTION_IM(x) \
    CPIE_EXP_FUNCTION_DEC_BINARY_PIPE(x)

#define CPIE_EXP_FUNCTION_DEF_BINARY(x)         \
    CPIE_EXP_FUNCTION_DEF_BINARY_FUNCTION(x)    \
    CPIE_EXP_FUNCTION_DEF_BINARY_FUNCTION_I(x)  \
    CPIE_EXP_FUNCTION_DEF_BINARY_FUNCTION_IM(x) \
    CPIE_EXP_FUNCTION_DEF_BINARY_PIPE(x)

#define CPIE_EXP_FUNCTION_DEF_BINARY_T(x, FUNC_T)     \
    CPIE_EXP_FUNCTION_DEF_BINARY_FUNC_T(x, FUNC_T)    \
    CPIE_EXP_FUNCTION_DEF_BINARY_FUNC_T_I(x, FUNC_T)  \
    CPIE_EXP_FUNCTION_DEF_BINARY_FUNC_T_IM(x, FUNC_T) \
    CPIE_EXP_FUNCTION_DEF_BINARY_PIPE(x)

#define CPIE_EXP_FUNCTION_DEF_BINARY_F(x, FUNC)   \
    CPIE_EXP_FUNCTION_DEF_BINARY_FUNC(x, FUNC)    \
    CPIE_EXP_FUNCTION_DEF_BINARY_FUNC_I(x, FUNC)  \
    CPIE_EXP_FUNCTION_DEF_BINARY_FUNC_IM(x, FUNC) \
    CPIE_EXP_FUNCTION_DEF_BINARY_PIPE(x)

#pragma endregion

#endif // CPI_MPL_OPERATION_EXP_FUNCTION_HXX