#ifndef CPIE_MPL_TENSOR_VIEWS_VIEW_PIPES_HXX
#define CPIE_MPL_TENSOR_VIEWS_VIEW_PIPES_HXX

#pragma region no template args

#define CPIE_MPL_PIPES_DEC_DUMMY(x) \
    namespace details               \
    {                               \
        struct dummy_##x##T;        \
    }

#define CPIE_MPL_PIPES_DEC_DUMMY_FN(x, DEC_TEMPLATE_FUNC) \
    namespace details                                     \
    {                                                     \
        template <DEC_TEMPLATE_FUNC>                      \
        struct dummy_##x##FT;                             \
    }

#define CPIE_MPL_PIPES_DEC_FUNC(x) \
    _NODISCARD constexpr auto x();

#define CPIE_MPL_PIPES_DEC_FUNC_FN(x, DEC_TEMPLATE_FUNC, FUNC) \
    template <DEC_TEMPLATE_FUNC>                               \
    _NODISCARD constexpr auto x(FUNC f);

#define CPIE_MPL_PIPES_DEC_PIPE(x) \
    template <typename T>          \
    _NODISCARD constexpr auto operator|(T &&, details::dummy_##x##T dummy);

#define CPIE_MPL_PIPES_DEC_PIPE_FN(x, DEC_TEMPLATE_FUNC, FUNC) \
    template <DEC_TEMPLATE_FUNC, typename T>                   \
    _NODISCARD constexpr auto operator|(T &&, details::dummy_##x##FT<FUNC> dummy);

#define CPIE_MPL_PIPES_DEC(name)   \
    CPIE_MPL_PIPES_DEC_DUMMY(name) \
    CPIE_MPL_PIPES_DEC_FUNC(name)  \
    CPIE_MPL_PIPES_DEC_PIPE(name)

#define CPIE_MPL_PIPES_DEC_FN(name, DEC_TEMPLATE_FUNC, FUNC)  \
    CPIE_MPL_PIPES_DEC_DUMMY_FN(name, DEC_TEMPLATE_FUNC)      \
    CPIE_MPL_PIPES_DEC_FUNC_FN(name, DEC_TEMPLATE_FUNC, FUNC) \
    CPIE_MPL_PIPES_DEC_PIPE_FN(name, DEC_TEMPLATE_FUNC, FUNC)

#define CPIE_MPL_PIPES_DEC_XV(name) \
    CPIE_MPL_PIPES_DEC(v_##name)    \
    CPIE_MPL_PIPES_DEC(x_##name)

#define CPIE_MPL_PIPES_DEF_DUMMY(x)                     \
    namespace details                                   \
    {                                                   \
        struct dummy_##x##T                             \
        {                                               \
            template <typename T>                       \
            _NODISCARD constexpr auto operator()(T &&v) \
            {                                           \
                return cpie::x(std::forward<T>(v));     \
            }                                           \
        };                                              \
    }

#define CPIE_MPL_PIPES_DEF_DUMMY_FN(x, DEC_TEMPLATE_FUNC, FUNC) \
    namespace details                                           \
    {                                                           \
        template <DEC_TEMPLATE_FUNC>                            \
        struct dummy_##x##FT                                    \
        {                                                       \
            FUNC f;                                             \
            template <typename T>                               \
            _NODISCARD constexpr auto operator()(T &&v)         \
            {                                                   \
                return cpie::x(std::forward<T>(v), f);          \
            }                                                   \
        };                                                      \
    }

#define CPIE_MPL_PIPES_DEF_FUNC(x)      \
    constexpr auto x()                  \
    {                                   \
        return details::dummy_##x##T{}; \
    }

#define CPIE_MPL_PIPES_DEF_FUNC_FN(x, DEC_TEMPLATE_FUNC, FUNC) \
    template <DEC_TEMPLATE_FUNC>                               \
    constexpr auto x(FUNC f)                                   \
    {                                                          \
        return details::dummy_##x##FT<FUNC>{f};                \
    }

#define CPIE_MPL_PIPES_DEF_PIPE(x)                               \
    template <typename T>                                        \
    constexpr auto operator|(T &&v, details::dummy_##x##T dummy) \
    {                                                            \
        return dummy.template operator()(std::forward<T>(v));    \
    }

#define CPIE_MPL_PIPES_DEF_PIPE_FN(x, DEC_TEMPLATE_FUNC, FUNC)          \
    template <DEC_TEMPLATE_FUNC, typename T>                            \
    constexpr auto operator|(T &&v, details::dummy_##x##FT<FUNC> dummy) \
    {                                                                   \
        return dummy.template operator()(std::forward<T>(v));           \
    }

#define CPIE_MPL_PIPES_DEF(name)   \
    CPIE_MPL_PIPES_DEF_DUMMY(name) \
    CPIE_MPL_PIPES_DEF_FUNC(name)  \
    CPIE_MPL_PIPES_DEF_PIPE(name)

#define CPIE_MPL_PIPES_DEF_FN(name, DEC_TEMPLATE_FUNC, FUNC)   \
    CPIE_MPL_PIPES_DEF_DUMMY_FN(name, DEC_TEMPLATE_FUNC, FUNC) \
    CPIE_MPL_PIPES_DEF_FUNC_FN(name, DEC_TEMPLATE_FUNC, FUNC)  \
    CPIE_MPL_PIPES_DEF_PIPE_FN(name, DEC_TEMPLATE_FUNC, FUNC)

#define CPIE_MPL_PIPES_DEF_XV(name) \
    CPIE_MPL_PIPES_DEF(v_##name)    \
    CPIE_MPL_PIPES_DEF(x_##name)

#pragma endregion

#pragma region inplace and mask

#define CPIE_MPL_PIPES_DEC_PIPE_INPLACE(x) \
    template <typename T>                  \
    constexpr auto &operator|(T &&, details::dummy_##x##T dummy);

#define CPIE_MPL_PIPES_DEC_INPLACE(name) \
    CPIE_MPL_PIPES_DEC_DUMMY(name)       \
    CPIE_MPL_PIPES_DEC_FUNC(name)        \
    CPIE_MPL_PIPES_DEC_PIPE_INPLACE(name)

#define CPIE_MPL_PIPES_DEF_DUMMY_INPLACE(x)         \
    namespace details                               \
    {                                               \
        struct dummy_##x##T                         \
        {                                           \
            template <typename T>                   \
            constexpr auto &operator()(T &&v)       \
            {                                       \
                return cpie::x(std::forward<T>(v)); \
            }                                       \
        };                                          \
    }

#define CPIE_MPL_PIPES_DEF_PIPE_INPLACE(x)                        \
    template <typename T>                                         \
    constexpr auto &operator|(T &&v, details::dummy_##x##T dummy) \
    {                                                             \
        return dummy.template operator()(std::forward<T>(v));     \
    }

#define CPIE_MPL_PIPES_DEF_INPLACE(name)   \
    CPIE_MPL_PIPES_DEF_DUMMY_INPLACE(name) \
    CPIE_MPL_PIPES_DEF_FUNC(name)          \
    CPIE_MPL_PIPES_DEF_PIPE_INPLACE(name)

#define CPIE_MPL_PIPES_DEC_DUMMY_INPLACE_MASK(x) \
    namespace details                            \
    {                                            \
        template <typename Mask>                 \
        struct dummy_##x##_maskT;                \
    }

// cosnt Mask & 可以允许临时量
#define CPIE_MPL_PIPES_DEC_FUNC_INPLACE_MASK(x) \
    template <typename Mask>                    \
    _NODISCARD constexpr auto x(Mask &&);

#define CPIE_MPL_PIPES_DEC_PIPE_INPLACE_MASK(x) \
    template <typename T, typename Mask>        \
    constexpr auto &operator|(T &&, details::dummy_##x##_maskT<Mask> dummy);

#define CPIE_MPL_PIPES_DEC_INPLACE_MASK(name)   \
    CPIE_MPL_PIPES_DEC_DUMMY_INPLACE_MASK(name) \
    CPIE_MPL_PIPES_DEC_FUNC_INPLACE_MASK(name)  \
    CPIE_MPL_PIPES_DEC_PIPE_INPLACE_MASK(name)

#define CPIE_MPL_PIPES_DEF_DUMMY_INPLACE_MASK(x)          \
    namespace details                                     \
    {                                                     \
        template <typename Mask>                          \
        struct dummy_##x##_maskT                          \
        {                                                 \
            const Mask &mask;                             \
            template <typename T>                         \
            constexpr auto &operator()(T &&v)             \
            {                                             \
                return cpie::x(std::forward<T>(v), mask); \
            }                                             \
        };                                                \
    }

#define CPIE_MPL_PIPES_DEF_FUNC_INPLACE_MASK(x)                                                     \
    template <typename Mask>                                                                        \
    constexpr auto x(Mask &&mask)                                                                   \
    {                                                                                               \
        return details::dummy_##x##_maskT<std::remove_reference_t<Mask>>{std::forward<Mask>(mask)}; \
    }

#define CPIE_MPL_PIPES_DEF_PIPE_INPLACE_MASK(x)                              \
    template <typename T, typename Mask>                                     \
    constexpr auto &operator|(T &&v, details::dummy_##x##_maskT<Mask> dummy) \
    {                                                                        \
        return dummy.template operator()(std::forward<T>(v));                \
    }

#define CPIE_MPL_PIPES_DEF_INPLACE_MASK(name)   \
    CPIE_MPL_PIPES_DEF_DUMMY_INPLACE_MASK(name) \
    CPIE_MPL_PIPES_DEF_FUNC_INPLACE_MASK(name)  \
    CPIE_MPL_PIPES_DEF_PIPE_INPLACE_MASK(name)

#pragma endregion

#pragma region binary short cuts

#define CPIE_MPL_PIPES_BINARY_DEC_DUMMY(x) \
    namespace details                      \
    {                                      \
        template <typename RHT>            \
        struct dummy_##x##T;               \
    }

#define CPIE_MPL_PIPES_BINARY_DEC_DUMMY_TARGS(x, TARGS_DECS) \
    namespace details                                        \
    {                                                        \
        template <TARGS_DECS, typename RHT>                  \
        struct dummy_##x##T;                                 \
    }

#define CPIE_MPL_PIPES_BINARY_DEC_FUNC(x) \
    template <typename RHT>               \
    _NODISCARD constexpr auto x(RHT &&);

#define CPIE_MPL_PIPES_BINARY_DEC_FUNC_TARGS(x, TARGS_DECS) \
    template <TARGS_DECS, typename RHT>                     \
    _NODISCARD constexpr auto x(RHT &&);

#define CPIE_MPL_PIPES_BINARY_DEC_PIPE(x) \
    template <typename LHT, typename RHT> \
    _NODISCARD constexpr auto operator|(LHT &&, details::dummy_##x##T<RHT> dummy);

#define CPIE_MPL_PIPES_BINARY_DEC_PIPE_TARGS(x, TARGS_DECS, TARGS) \
    template <TARGS_DECS, typename LHT, typename RHT>              \
    _NODISCARD constexpr auto operator|(LHT &&, details::dummy_##x##T<TARGS, RHT> dummy);

#define CPIE_MPL_PIPES_BINARY_DEC(name)   \
    CPIE_MPL_PIPES_BINARY_DEC_DUMMY(name) \
    CPIE_MPL_PIPES_BINARY_DEC_FUNC(name)  \
    CPIE_MPL_PIPES_BINARY_DEC_PIPE(name)

#define CPIE_MPL_PIPES_BINARY_DEC_TARGS(name, TARGS_DECS, TARGS) \
    CPIE_MPL_PIPES_BINARY_DEC_DUMMY_TARGS(name, TARGS_DECS)      \
    CPIE_MPL_PIPES_BINARY_DEC_FUNC_TARGS(name, TARGS_DECS)       \
    CPIE_MPL_PIPES_BINARY_DEC_PIPE_TARGS(name, TARGS_DECS, TARGS)

#define CPIE_MPL_PIPES_BINARY_DEF_DUMMY(x)                                                                                                                \
    namespace details                                                                                                                                     \
    {                                                                                                                                                     \
        template <typename RHT>                                                                                                                           \
        struct dummy_##x##T                                                                                                                               \
        {                                                                                                                                                 \
            using rhs_refer_type = std::conditional_t<concepts::PieView<RHT>, std::add_const_t<RHT>, std::add_lvalue_reference_t<std::add_const_t<RHT>>>; \
            rhs_refer_type rhs;                                                                                                                           \
            template <typename LHT>                                                                                                                       \
            _NODISCARD constexpr auto operator()(LHT &&lhs) const                                                                                         \
            {                                                                                                                                             \
                return cpie::x(std::forward<LHT>(lhs), rhs);                                                                                              \
            }                                                                                                                                             \
        };                                                                                                                                                \
    }

#define CPIE_MPL_PIPES_BINARY_DEF_DUMMY_TARGS(x, TARGS_DECS, TARGS)                                                                                       \
    namespace details                                                                                                                                     \
    {                                                                                                                                                     \
        template <TARGS_DECS, typename RHT>                                                                                                               \
        struct dummy_##x##T                                                                                                                               \
        {                                                                                                                                                 \
            using rhs_refer_type = std::conditional_t<concepts::PieView<RHT>, std::add_const_t<RHT>, std::add_lvalue_reference_t<std::add_const_t<RHT>>>; \
            rhs_refer_type rhs;                                                                                                                           \
            template <typename LHT>                                                                                                                       \
            _NODISCARD constexpr auto operator()(LHT &&lhs) const                                                                                         \
            {                                                                                                                                             \
                return cpie::x<TARGS>(std::forward<LHT>(lhs), rhs);                                                                                       \
            }                                                                                                                                             \
        };                                                                                                                                                \
    }

#define CPIE_MPL_PIPES_BINARY_DEF_FUNC(x)                              \
    template <typename RHT>                                            \
    constexpr auto x(RHT &&rhs)                                        \
    {                                                                  \
        using NoRefer = std::remove_reference_t<RHT>;                  \
        return details::dummy_##x##T<NoRefer>{std::forward<RHT>(rhs)}; \
    }

#define CPIE_MPL_PIPES_BINARY_DEF_FUNC_TARGS(x, TARGS_DECS, TARGS)            \
    template <TARGS_DECS, typename RHT>                                       \
    constexpr auto x(RHT &&rhs)                                               \
    {                                                                         \
        using NoRefer = std::remove_reference_t<RHT>;                         \
        return details::dummy_##x##T<TARGS, NoRefer>{std::forward<RHT>(rhs)}; \
    }

#define CPIE_MPL_PIPES_BINARY_DEF_PIPE(x)                                 \
    template <typename LHT, typename RHT>                                 \
    constexpr auto operator|(LHT &&lhs, details::dummy_##x##T<RHT> dummy) \
    {                                                                     \
        return dummy.template operator()(std::forward<LHT>(lhs));         \
    }

#define CPIE_MPL_PIPES_BINARY_DEF_PIPE_TARGS(x, TARGS_DECS, TARGS)               \
    template <TARGS_DECS, typename LHT, typename RHT>                            \
    constexpr auto operator|(LHT &&lhs, details::dummy_##x##T<TARGS, RHT> dummy) \
    {                                                                            \
        return dummy.template operator()(std::forward<LHT>(lhs));                \
    }

#define CPIE_MPL_PIPES_BINARY_DEF(name)   \
    CPIE_MPL_PIPES_BINARY_DEF_DUMMY(name) \
    CPIE_MPL_PIPES_BINARY_DEF_FUNC(name)  \
    CPIE_MPL_PIPES_BINARY_DEF_PIPE(name)

#define CPIE_MPL_PIPES_BINARY_DEF_TARGS(name, TARGS_DECS, TARGS)   \
    CPIE_MPL_PIPES_BINARY_DEF_DUMMY_TARGS(name, TARGS_DECS, TARGS) \
    CPIE_MPL_PIPES_BINARY_DEF_FUNC_TARGS(name, TARGS_DECS, TARGS)  \
    CPIE_MPL_PIPES_BINARY_DEF_PIPE_TARGS(name, TARGS_DECS, TARGS)
// inplace

#define CPIE_MPL_PIPES_BINARY_DEC_PIPE_INPLACE(x) \
    template <typename LHT, typename RHT>         \
    constexpr auto &operator|(LHT &&, details::dummy_##x##T<RHT> dummy);

#define CPIE_MPL_PIPES_BINARY_DEC_INPLACE(name) \
    CPIE_MPL_PIPES_BINARY_DEC_DUMMY(name)       \
    CPIE_MPL_PIPES_BINARY_DEC_FUNC(name)        \
    CPIE_MPL_PIPES_BINARY_DEC_PIPE_INPLACE(name)

#define CPIE_MPL_PIPES_BINARY_DEF_DUMMY_INPLACE(x)                                                                                                        \
    namespace details                                                                                                                                     \
    {                                                                                                                                                     \
        template <typename RHT>                                                                                                                           \
        struct dummy_##x##T                                                                                                                               \
        {                                                                                                                                                 \
            using rhs_refer_type = std::conditional_t<concepts::PieView<RHT>, std::add_const_t<RHT>, std::add_lvalue_reference_t<std::add_const_t<RHT>>>; \
            rhs_refer_type rhs;                                                                                                                           \
            template <typename LHT>                                                                                                                       \
            constexpr auto &operator()(LHT &&lhs) const                                                                                                   \
            {                                                                                                                                             \
                return cpie::x(std::forward<LHT>(lhs), rhs);                                                                                              \
            }                                                                                                                                             \
        };                                                                                                                                                \
    }

#define CPIE_MPL_PIPES_BINARY_DEF_PIPE_INPLACE(x)                          \
    template <typename LHT, typename RHT>                                  \
    constexpr auto &operator|(LHT &&lhs, details::dummy_##x##T<RHT> dummy) \
    {                                                                      \
        return dummy.template operator()(std::forward<LHT>(lhs));          \
    }

#define CPIE_MPL_PIPES_BINARY_DEF_INPLACE(name)   \
    CPIE_MPL_PIPES_BINARY_DEF_DUMMY_INPLACE(name) \
    CPIE_MPL_PIPES_BINARY_DEF_FUNC(name)          \
    CPIE_MPL_PIPES_BINARY_DEF_PIPE_INPLACE(name)

// inplace mask
#define CPIE_MPL_PIPES_BINARY_DEC_DUMMY_INPLACE_MASK(x) \
    namespace details                                   \
    {                                                   \
        template <typename RHT, typename Mask>          \
        struct dummy_##x##T;                            \
    }

#define CPIE_MPL_PIPES_BINARY_DEC_FUNC_INPLACE_MASK(x) \
    template <typename RHT, typename Mask>             \
    _NODISCARD constexpr auto x(RHT &&, Mask &&);

#define CPIE_MPL_PIPES_BINARY_DEC_PIPE_INPLACE_MASK(x)   \
    template <typename LHT, typename RHT, typename Mask> \
    constexpr auto &operator|(LHT &&, details::dummy_##x##T<RHT, Mask> dummy);

#define CPIE_MPL_PIPES_BINARY_DEC_INPLACE_MASK(name)   \
    CPIE_MPL_PIPES_BINARY_DEC_DUMMY_INPLACE_MASK(name) \
    CPIE_MPL_PIPES_BINARY_DEC_FUNC_INPLACE_MASK(name)  \
    CPIE_MPL_PIPES_BINARY_DEC_PIPE_INPLACE_MASK(name)

#define CPIE_MPL_PIPES_BINARY_DEF_DUMMY_INPLACE_MASK(x)                                                                                                   \
    namespace details                                                                                                                                     \
    {                                                                                                                                                     \
        template <typename RHT, typename Mask>                                                                                                            \
        struct dummy_##x##T                                                                                                                               \
        {                                                                                                                                                 \
            using rhs_refer_type = std::conditional_t<concepts::PieView<RHT>, std::add_const_t<RHT>, std::add_lvalue_reference_t<std::add_const_t<RHT>>>; \
            rhs_refer_type rhs;                                                                                                                           \
            const Mask &mask;                                                                                                                             \
            template <typename LHT>                                                                                                                       \
            constexpr auto &operator()(LHT &&lhs) const                                                                                                   \
            {                                                                                                                                             \
                return cpie::x(std::forward<LHT>(lhs), rhs, mask);                                                                                        \
            }                                                                                                                                             \
        };                                                                                                                                                \
    }

#define CPIE_MPL_PIPES_BINARY_DEF_FUNC_INPLACE_MASK(x)                                                                      \
    template <typename RHT, typename Mask>                                                                                  \
    constexpr auto x(RHT &&rhs, Mask &&mask)                                                                                \
    {                                                                                                                       \
        return details::dummy_##x##T<RHT, std::remove_reference_t<Mask>>{std::forward<RHT>(rhs), std::forward<Mask>(mask)}; \
    }

#define CPIE_MPL_PIPES_BINARY_DEF_PIPE_INPLACE_MASK(x)                           \
    template <typename LHT, typename RHT, typename Mask>                         \
    constexpr auto &operator|(LHT &&lhs, details::dummy_##x##T<RHT, Mask> dummy) \
    {                                                                            \
        return dummy.template operator()(std::forward<LHT>(lhs));                \
    }

#define CPIE_MPL_PIPES_BINARY_DEF_INPLACE_MASK(name)   \
    CPIE_MPL_PIPES_BINARY_DEF_DUMMY_INPLACE_MASK(name) \
    CPIE_MPL_PIPES_BINARY_DEF_FUNC_INPLACE_MASK(name)  \
    CPIE_MPL_PIPES_BINARY_DEF_PIPE_INPLACE_MASK(name)
#pragma endregion

#pragma region with template args

#define CPIE_MPL_PIPES_DEC_DUMMY_WITH_TARGS(x, DEC_TEMPLATE_ARGS) \
    namespace details                                             \
    {                                                             \
        template <DEC_TEMPLATE_ARGS>                              \
        struct dummy_##x##T;                                      \
    }

#define CPIE_MPL_PIPES_DEC_DUMMY_WITH_TARGS_FN(x, DEC_TEMPLATE_ARGS, DEC_TEMPLATE_FUNC) \
    namespace details                                                                   \
    {                                                                                   \
        template <DEC_TEMPLATE_FUNC, DEC_TEMPLATE_ARGS>                                 \
        struct dummy_##x##FT;                                                           \
    }

#define CPIE_MPL_PIPES_DEC_DUMMY_O1_WITH_TARGS(x, DEC_TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1) \
    namespace details                                                                     \
    {                                                                                     \
        template <DEC_TEMPLATE_ARGS0>                                                     \
        struct dummy_##x##T;                                                              \
        template <DEC_TEMPLATE_ARGS1>                                                     \
        struct dummy_##x##O1T;                                                            \
    }

#define CPIE_MPL_PIPES_DEC_DUMMY_O2_WITH_TARGS(x, DEC_TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2) \
    namespace details                                                                                         \
    {                                                                                                         \
        template <DEC_TEMPLATE_ARGS0>                                                                         \
        struct dummy_##x##T;                                                                                  \
        template <DEC_TEMPLATE_ARGS1>                                                                         \
        struct dummy_##x##O1T;                                                                                \
        template <DEC_TEMPLATE_ARGS2>                                                                         \
        struct dummy_##x##O2T;                                                                                \
    }

#define CPIE_MPL_PIPES_DEC_DUMMY_O3_WITH_TARGS(x, DEC_TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, DEC_TEMPLATE_ARGS3) \
    namespace details                                                                                                             \
    {                                                                                                                             \
        template <DEC_TEMPLATE_ARGS0>                                                                                             \
        struct dummy_##x##T;                                                                                                      \
        template <DEC_TEMPLATE_ARGS1>                                                                                             \
        struct dummy_##x##O1T;                                                                                                    \
        template <DEC_TEMPLATE_ARGS2>                                                                                             \
        struct dummy_##x##O2T;                                                                                                    \
        template <DEC_TEMPLATE_ARGS3>                                                                                             \
        struct dummy_##x##O3T;                                                                                                    \
    }

#define CPIE_MPL_PIPES_DEC_FUNC_WITH_TARGS(x, DEC_TEMPLATE_ARGS) \
    template <DEC_TEMPLATE_ARGS>                                 \
    _NODISCARD constexpr auto x();

#define CPIE_MPL_PIPES_DEC_FUNC_WITH_TARGS_FN(x, DEC_TEMPLATE_ARGS, DEC_TEMPLATE_FUNC, FUNC) \
    template <DEC_TEMPLATE_ARGS, DEC_TEMPLATE_FUNC>                                          \
    _NODISCARD constexpr auto x(FUNC f);

#define CPIE_MPL_PIPES_DEC_FUNC_O1_WITH_TARGS(x, DEC_TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1) \
    template <DEC_TEMPLATE_ARGS0>                                                        \
    _NODISCARD constexpr auto x();                                                       \
    template <DEC_TEMPLATE_ARGS1>                                                        \
    _NODISCARD constexpr auto x();

#define CPIE_MPL_PIPES_DEC_FUNC_O2_WITH_TARGS(x, DEC_TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2) \
    template <DEC_TEMPLATE_ARGS0>                                                                            \
    _NODISCARD constexpr auto x();                                                                           \
    template <DEC_TEMPLATE_ARGS1>                                                                            \
    _NODISCARD constexpr auto x();                                                                           \
    template <DEC_TEMPLATE_ARGS2>                                                                            \
    _NODISCARD constexpr auto x();

#define CPIE_MPL_PIPES_DEC_FUNC_O3_WITH_TARGS(x, DEC_TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, DEC_TEMPLATE_ARGS3) \
    template <DEC_TEMPLATE_ARGS0>                                                                                                \
    _NODISCARD constexpr auto x();                                                                                               \
    template <DEC_TEMPLATE_ARGS1>                                                                                                \
    _NODISCARD constexpr auto x();                                                                                               \
    template <DEC_TEMPLATE_ARGS2>                                                                                                \
    _NODISCARD constexpr auto x();                                                                                               \
    template <DEC_TEMPLATE_ARGS3>                                                                                                \
    _NODISCARD constexpr auto x();

#define CPIE_MPL_PIPES_DEC_PIPE_WITH_TARGS(x, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS) \
    template <DEC_TEMPLATE_ARGS, typename T>                                    \
    _NODISCARD constexpr auto operator|(T &&, details::dummy_##x##T<TEMPLATE_ARGS> dummy);

#define CPIE_MPL_PIPES_DEC_PIPE_WITH_TARGS_FN(x, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS, DEC_TEMPLATE_FUNC, FUNC) \
    template <DEC_TEMPLATE_ARGS, DEC_TEMPLATE_FUNC, typename T>                                             \
    _NODISCARD constexpr auto operator|(T &&, details::dummy_##x##FT<FUNC, TEMPLATE_ARGS> dummy);

#define CPIE_MPL_PIPES_DEC_PIPE_O1_WITH_TARGS(x, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1) \
    template <DEC_TEMPLATE_ARGS0, typename T>                                                                            \
    _NODISCARD constexpr auto operator|(T &&, details::dummy_##x##T<TEMPLATE_ARGS0> dummy);                              \
    template <DEC_TEMPLATE_ARGS1, typename T>                                                                            \
    _NODISCARD constexpr auto operator|(T &&, details::dummy_##x##O1T<TEMPLATE_ARGS1> dummy);

#define CPIE_MPL_PIPES_DEC_PIPE_O2_WITH_TARGS(x, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2) \
    template <DEC_TEMPLATE_ARGS0, typename T>                                                                                                                \
    _NODISCARD constexpr auto operator|(T &&, details::dummy_##x##T<TEMPLATE_ARGS0> dummy);                                                                  \
    template <DEC_TEMPLATE_ARGS1, typename T>                                                                                                                \
    _NODISCARD constexpr auto operator|(T &&, details::dummy_##x##O1T<TEMPLATE_ARGS1> dummy);                                                                \
    template <DEC_TEMPLATE_ARGS2, typename T>                                                                                                                \
    _NODISCARD constexpr auto operator|(T &&, details::dummy_##x##O2T<TEMPLATE_ARGS2> dummy);

#define CPIE_MPL_PIPES_DEC_PIPE_O3_WITH_TARGS(x, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2, DEC_TEMPLATE_ARGS3, TEMPLATE_ARGS3) \
    template <DEC_TEMPLATE_ARGS0, typename T>                                                                                                                                                    \
    _NODISCARD constexpr auto operator|(T &&, details::dummy_##x##T<TEMPLATE_ARGS0> dummy);                                                                                                      \
    template <DEC_TEMPLATE_ARGS1, typename T>                                                                                                                                                    \
    _NODISCARD constexpr auto operator|(T &&, details::dummy_##x##O1T<TEMPLATE_ARGS1> dummy);                                                                                                    \
    template <DEC_TEMPLATE_ARGS2, typename T>                                                                                                                                                    \
    _NODISCARD constexpr auto operator|(T &&, details::dummy_##x##O2T<TEMPLATE_ARGS2> dummy);                                                                                                    \
    template <DEC_TEMPLATE_ARGS3, typename T>                                                                                                                                                    \
    _NODISCARD constexpr auto operator|(T &&, details::dummy_##x##O3T<TEMPLATE_ARGS3> dummy);

#define CPIE_MPL_PIPES_DEC_WITH_TARGS(name, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS) \
    CPIE_MPL_PIPES_DEC_DUMMY_WITH_TARGS(name, DEC_TEMPLATE_ARGS)              \
    CPIE_MPL_PIPES_DEC_FUNC_WITH_TARGS(name, DEC_TEMPLATE_ARGS)               \
    CPIE_MPL_PIPES_DEC_PIPE_WITH_TARGS(name, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS)

#define CPIE_MPL_PIPES_DEC_WITH_TARGS_FN(name, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS, DEC_TEMPLATE_FUNC, FUNC) \
    CPIE_MPL_PIPES_DEC_DUMMY_WITH_TARGS_FN(name, DEC_TEMPLATE_ARGS, DEC_TEMPLATE_FUNC)                    \
    CPIE_MPL_PIPES_DEC_FUNC_WITH_TARGS_FN(name, DEC_TEMPLATE_ARGS, DEC_TEMPLATE_FUNC, FUNC)               \
    CPIE_MPL_PIPES_DEC_PIPE_WITH_TARGS_FN(name, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS, DEC_TEMPLATE_FUNC, FUNC)

#define CPIE_MPL_PIPES_DEC_O1_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1) \
    CPIE_MPL_PIPES_DEC_DUMMY_O1_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1)                               \
    CPIE_MPL_PIPES_DEC_FUNC_O1_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1)                                \
    CPIE_MPL_PIPES_DEC_PIPE_O1_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1)

#define CPIE_MPL_PIPES_DEC_O2_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2) \
    CPIE_MPL_PIPES_DEC_DUMMY_O2_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2)                                               \
    CPIE_MPL_PIPES_DEC_FUNC_O2_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2)                                                \
    CPIE_MPL_PIPES_DEC_PIPE_O2_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2)

#define CPIE_MPL_PIPES_DEC_O3_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2, DEC_TEMPLATE_ARGS3, TEMPLATE_ARGS3) \
    CPIE_MPL_PIPES_DEC_DUMMY_O3_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, DEC_TEMPLATE_ARGS3)                                                               \
    CPIE_MPL_PIPES_DEC_FUNC_O3_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, DEC_TEMPLATE_ARGS3)                                                                \
    CPIE_MPL_PIPES_DEC_PIPE_O3_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2, DEC_TEMPLATE_ARGS3, TEMPLATE_ARGS3)

#define CPIE_MPL_PIPES_DEC_XV_WITH_TARGS(name, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS)                              \
    CPIE_MPL_PIPES_DEC_WITH_TARGS(v_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS), CPIE_MACRO_ARG(TEMPLATE_ARGS)) \
    CPIE_MPL_PIPES_DEC_WITH_TARGS(x_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS), CPIE_MACRO_ARG(TEMPLATE_ARGS))

#define CPIE_MPL_PIPES_DEC_XV_O1_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1)                                                              \
    CPIE_MPL_PIPES_DEC_O1_WITH_TARGS(v_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS0), CPIE_MACRO_ARG(TEMPLATE_ARGS0), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS1), CPIE_MACRO_ARG(TEMPLATE_ARGS1)) \
    CPIE_MPL_PIPES_DEC_O1_WITH_TARGS(x_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS0), CPIE_MACRO_ARG(TEMPLATE_ARGS0), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS1), CPIE_MACRO_ARG(TEMPLATE_ARGS1))

#define CPIE_MPL_PIPES_DEC_XV_O2_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2)                                                                                              \
    CPIE_MPL_PIPES_DEC_O2_WITH_TARGS(v_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS0), CPIE_MACRO_ARG(TEMPLATE_ARGS0), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS1), CPIE_MACRO_ARG(TEMPLATE_ARGS1), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS2), CPIE_MACRO_ARG(TEMPLATE_ARGS2)) \
    CPIE_MPL_PIPES_DEC_O2_WITH_TARGS(x_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS0), CPIE_MACRO_ARG(TEMPLATE_ARGS0), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS1), CPIE_MACRO_ARG(TEMPLATE_ARGS1), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS2), CPIE_MACRO_ARG(TEMPLATE_ARGS2))

#define CPIE_MPL_PIPES_DEC_XV_O3_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2, DEC_TEMPLATE_ARGS3, TEMPLATE_ARGS3)                                                                                                                              \
    CPIE_MPL_PIPES_DEC_O3_WITH_TARGS(v_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS0), CPIE_MACRO_ARG(TEMPLATE_ARGS0), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS1), CPIE_MACRO_ARG(TEMPLATE_ARGS1), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS2), CPIE_MACRO_ARG(TEMPLATE_ARGS2), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS3), CPIE_MACRO_ARG(TEMPLATE_ARGS3)) \
    CPIE_MPL_PIPES_DEC_O3_WITH_TARGS(x_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS0), CPIE_MACRO_ARG(TEMPLATE_ARGS0), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS1), CPIE_MACRO_ARG(TEMPLATE_ARGS1), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS2), CPIE_MACRO_ARG(TEMPLATE_ARGS2), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS3), CPIE_MACRO_ARG(TEMPLATE_ARGS3))

#define CPIE_MPL_PIPES_DEF_DUMMY_WITH_TARGS(x, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS) \
    namespace details                                                            \
    {                                                                            \
        template <DEC_TEMPLATE_ARGS>                                             \
        struct dummy_##x##T                                                      \
        {                                                                        \
            template <typename T>                                                \
            _NODISCARD constexpr auto operator()(T &&v)                          \
            {                                                                    \
                return cpie::x<TEMPLATE_ARGS>(std::forward<T>(v));               \
            }                                                                    \
        };                                                                       \
    }

#define CPIE_MPL_PIPES_DEF_DUMMY_WITH_TARGS_FN(x, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS, DEC_TEMPLATE_FUNC, FUNC) \
    namespace details                                                                                        \
    {                                                                                                        \
        template <DEC_TEMPLATE_FUNC, DEC_TEMPLATE_ARGS>                                                      \
        struct dummy_##x##FT                                                                                 \
        {                                                                                                    \
            FUNC _F;                                                                                         \
            template <typename T>                                                                            \
            _NODISCARD constexpr auto operator()(T &&v)                                                      \
            {                                                                                                \
                return cpie::x<TEMPLATE_ARGS>(std::forward<T>(v), _F);                                       \
            }                                                                                                \
        };                                                                                                   \
    }

#define CPIE_MPL_PIPES_DEF_DUMMY_O1_WITH_TARGS(x, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1) \
    namespace details                                                                                                     \
    {                                                                                                                     \
        template <DEC_TEMPLATE_ARGS0>                                                                                     \
        struct dummy_##x##T                                                                                               \
        {                                                                                                                 \
            template <typename T>                                                                                         \
            _NODISCARD constexpr auto operator()(T &&v)                                                                   \
            {                                                                                                             \
                return cpie::x<TEMPLATE_ARGS0>(std::forward<T>(v));                                                       \
            }                                                                                                             \
        };                                                                                                                \
        template <DEC_TEMPLATE_ARGS1>                                                                                     \
        struct dummy_##x##O1T                                                                                             \
        {                                                                                                                 \
            template <typename T>                                                                                         \
            _NODISCARD constexpr auto operator()(T &&v)                                                                   \
            {                                                                                                             \
                return cpie::x<TEMPLATE_ARGS1>(std::forward<T>(v));                                                       \
            }                                                                                                             \
        };                                                                                                                \
    }

#define CPIE_MPL_PIPES_DEF_DUMMY_O2_WITH_TARGS(x, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2) \
    namespace details                                                                                                                                         \
    {                                                                                                                                                         \
        template <DEC_TEMPLATE_ARGS0>                                                                                                                         \
        struct dummy_##x##T                                                                                                                                   \
        {                                                                                                                                                     \
            template <typename T>                                                                                                                             \
            _NODISCARD constexpr auto operator()(T &&v)                                                                                                       \
            {                                                                                                                                                 \
                return cpie::x<TEMPLATE_ARGS0>(std::forward<T>(v));                                                                                           \
            }                                                                                                                                                 \
        };                                                                                                                                                    \
        template <DEC_TEMPLATE_ARGS1>                                                                                                                         \
        struct dummy_##x##O1T                                                                                                                                 \
        {                                                                                                                                                     \
            template <typename T>                                                                                                                             \
            _NODISCARD constexpr auto operator()(T &&v)                                                                                                       \
            {                                                                                                                                                 \
                return cpie::x<TEMPLATE_ARGS1>(std::forward<T>(v));                                                                                           \
            }                                                                                                                                                 \
        };                                                                                                                                                    \
        template <DEC_TEMPLATE_ARGS2>                                                                                                                         \
        struct dummy_##x##O2T                                                                                                                                 \
        {                                                                                                                                                     \
            template <typename T>                                                                                                                             \
            _NODISCARD constexpr auto operator()(T &&v)                                                                                                       \
            {                                                                                                                                                 \
                return cpie::x<TEMPLATE_ARGS2>(std::forward<T>(v));                                                                                           \
            }                                                                                                                                                 \
        };                                                                                                                                                    \
    }

#define CPIE_MPL_PIPES_DEF_DUMMY_O3_WITH_TARGS(x, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2, DEC_TEMPLATE_ARGS3, TEMPLATE_ARGS3) \
    namespace details                                                                                                                                                                             \
    {                                                                                                                                                                                             \
        template <DEC_TEMPLATE_ARGS0>                                                                                                                                                             \
        struct dummy_##x##T                                                                                                                                                                       \
        {                                                                                                                                                                                         \
            template <typename T>                                                                                                                                                                 \
            _NODISCARD constexpr auto operator()(T &&v)                                                                                                                                           \
            {                                                                                                                                                                                     \
                return cpie::x<TEMPLATE_ARGS0>(std::forward<T>(v));                                                                                                                               \
            }                                                                                                                                                                                     \
        };                                                                                                                                                                                        \
        template <DEC_TEMPLATE_ARGS1>                                                                                                                                                             \
        struct dummy_##x##O1T                                                                                                                                                                     \
        {                                                                                                                                                                                         \
            template <typename T>                                                                                                                                                                 \
            _NODISCARD constexpr auto operator()(T &&v)                                                                                                                                           \
            {                                                                                                                                                                                     \
                return cpie::x<TEMPLATE_ARGS1>(std::forward<T>(v));                                                                                                                               \
            }                                                                                                                                                                                     \
        };                                                                                                                                                                                        \
        template <DEC_TEMPLATE_ARGS2>                                                                                                                                                             \
        struct dummy_##x##O2T                                                                                                                                                                     \
        {                                                                                                                                                                                         \
            template <typename T>                                                                                                                                                                 \
            _NODISCARD constexpr auto operator()(T &&v)                                                                                                                                           \
            {                                                                                                                                                                                     \
                return cpie::x<TEMPLATE_ARGS2>(std::forward<T>(v));                                                                                                                               \
            }                                                                                                                                                                                     \
        };                                                                                                                                                                                        \
        template <DEC_TEMPLATE_ARGS3>                                                                                                                                                             \
        struct dummy_##x##O3T                                                                                                                                                                     \
        {                                                                                                                                                                                         \
            template <typename T>                                                                                                                                                                 \
            _NODISCARD constexpr auto operator()(T &&v)                                                                                                                                           \
            {                                                                                                                                                                                     \
                return cpie::x<TEMPLATE_ARGS3>(std::forward<T>(v));                                                                                                                               \
            }                                                                                                                                                                                     \
        };                                                                                                                                                                                        \
    }

#define CPIE_MPL_PIPES_DEF_FUNC_WITH_TARGS(x, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS) \
    template <DEC_TEMPLATE_ARGS>                                                \
    constexpr auto x()                                                          \
    {                                                                           \
        return details::dummy_##x##T<TEMPLATE_ARGS>{};                          \
    }

#define CPIE_MPL_PIPES_DEF_FUNC_WITH_TARGS_FN(x, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS, DEC_TEMPLATE_FUNC, FUNC) \
    template <DEC_TEMPLATE_ARGS, DEC_TEMPLATE_FUNC>                                                         \
    constexpr auto x(FUNC f)                                                                                \
    {                                                                                                       \
        return details::dummy_##x##FT<FUNC, TEMPLATE_ARGS>{f};                                              \
    }

#define CPIE_MPL_PIPES_DEF_FUNC_O1_WITH_TARGS(x, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1) \
    template <DEC_TEMPLATE_ARGS0>                                                                                        \
    constexpr auto x()                                                                                                   \
    {                                                                                                                    \
        return details::dummy_##x##T<TEMPLATE_ARGS0>{};                                                                  \
    }                                                                                                                    \
    template <DEC_TEMPLATE_ARGS1>                                                                                        \
    constexpr auto x()                                                                                                   \
    {                                                                                                                    \
        return details::dummy_##x##O1T<TEMPLATE_ARGS1>{};                                                                \
    }

#define CPIE_MPL_PIPES_DEF_FUNC_O2_WITH_TARGS(x, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2) \
    template <DEC_TEMPLATE_ARGS0>                                                                                                                            \
    constexpr auto x()                                                                                                                                       \
    {                                                                                                                                                        \
        return details::dummy_##x##T<TEMPLATE_ARGS0>{};                                                                                                      \
    }                                                                                                                                                        \
    template <DEC_TEMPLATE_ARGS1>                                                                                                                            \
    constexpr auto x()                                                                                                                                       \
    {                                                                                                                                                        \
        return details::dummy_##x##O1T<TEMPLATE_ARGS1>{};                                                                                                    \
    }                                                                                                                                                        \
    template <DEC_TEMPLATE_ARGS2>                                                                                                                            \
    constexpr auto x()                                                                                                                                       \
    {                                                                                                                                                        \
        return details::dummy_##x##O2T<TEMPLATE_ARGS2>{};                                                                                                    \
    }

#define CPIE_MPL_PIPES_DEF_FUNC_O3_WITH_TARGS(x, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2, DEC_TEMPLATE_ARGS3, TEMPLATE_ARGS3) \
    template <DEC_TEMPLATE_ARGS0>                                                                                                                                                                \
    constexpr auto x()                                                                                                                                                                           \
    {                                                                                                                                                                                            \
        return details::dummy_##x##T<TEMPLATE_ARGS0>{};                                                                                                                                          \
    }                                                                                                                                                                                            \
    template <DEC_TEMPLATE_ARGS1>                                                                                                                                                                \
    constexpr auto x()                                                                                                                                                                           \
    {                                                                                                                                                                                            \
        return details::dummy_##x##O1T<TEMPLATE_ARGS1>{};                                                                                                                                        \
    }                                                                                                                                                                                            \
    template <DEC_TEMPLATE_ARGS2>                                                                                                                                                                \
    constexpr auto x()                                                                                                                                                                           \
    {                                                                                                                                                                                            \
        return details::dummy_##x##O2T<TEMPLATE_ARGS2>{};                                                                                                                                        \
    }                                                                                                                                                                                            \
    template <DEC_TEMPLATE_ARGS3>                                                                                                                                                                \
    constexpr auto x()                                                                                                                                                                           \
    {                                                                                                                                                                                            \
        return details::dummy_##x##O3T<TEMPLATE_ARGS3>{};                                                                                                                                        \
    }

#define CPIE_MPL_PIPES_DEF_PIPE_WITH_TARGS(x, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS) \
    template <DEC_TEMPLATE_ARGS, typename T>                                    \
    constexpr auto operator|(T &&v, details::dummy_##x##T<TEMPLATE_ARGS> dummy) \
    {                                                                           \
        return dummy.template operator()(std::forward<T>(v));                   \
    }

#define CPIE_MPL_PIPES_DEF_PIPE_WITH_TARGS_FN(x, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS, DEC_TEMPLATE_FUNC, FUNC) \
    template <DEC_TEMPLATE_ARGS, DEC_TEMPLATE_FUNC, typename T>                                             \
    constexpr auto operator|(T &&v, details::dummy_##x##FT<FUNC, TEMPLATE_ARGS> dummy)                      \
    {                                                                                                       \
        return dummy.template operator()(std::forward<T>(v));                                               \
    }

#define CPIE_MPL_PIPES_DEF_PIPE_O1_WITH_TARGS(x, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1) \
    template <DEC_TEMPLATE_ARGS0, typename T>                                                                            \
    constexpr auto operator|(T &&v, details::dummy_##x##T<TEMPLATE_ARGS0> dummy)                                         \
    {                                                                                                                    \
        return dummy.template operator()(std::forward<T>(v));                                                            \
    }                                                                                                                    \
    template <DEC_TEMPLATE_ARGS1, typename T>                                                                            \
    constexpr auto operator|(T &&v, details::dummy_##x##O1T<TEMPLATE_ARGS1> dummy)                                       \
    {                                                                                                                    \
        return dummy.template operator()(std::forward<T>(v));                                                            \
    }

#define CPIE_MPL_PIPES_DEF_PIPE_O2_WITH_TARGS(x, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2) \
    template <DEC_TEMPLATE_ARGS0, typename T>                                                                                                                \
    constexpr auto operator|(T &&v, details::dummy_##x##T<TEMPLATE_ARGS0> dummy)                                                                             \
    {                                                                                                                                                        \
        return dummy.template operator()(std::forward<T>(v));                                                                                                \
    }                                                                                                                                                        \
    template <DEC_TEMPLATE_ARGS1, typename T>                                                                                                                \
    constexpr auto operator|(T &&v, details::dummy_##x##O1T<TEMPLATE_ARGS1> dummy)                                                                           \
    {                                                                                                                                                        \
        return dummy.template operator()(std::forward<T>(v));                                                                                                \
    }                                                                                                                                                        \
    template <DEC_TEMPLATE_ARGS2, typename T>                                                                                                                \
    constexpr auto operator|(T &&v, details::dummy_##x##O2T<TEMPLATE_ARGS2> dummy)                                                                           \
    {                                                                                                                                                        \
        return dummy.template operator()(std::forward<T>(v));                                                                                                \
    }

#define CPIE_MPL_PIPES_DEF_PIPE_O3_WITH_TARGS(x, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2, DEC_TEMPLATE_ARGS3, TEMPLATE_ARGS3) \
    template <DEC_TEMPLATE_ARGS0, typename T>                                                                                                                                                    \
    constexpr auto operator|(T &&v, details::dummy_##x##T<TEMPLATE_ARGS0> dummy)                                                                                                                 \
    {                                                                                                                                                                                            \
        return dummy.template operator()(std::forward<T>(v));                                                                                                                                    \
    }                                                                                                                                                                                            \
    template <DEC_TEMPLATE_ARGS1, typename T>                                                                                                                                                    \
    constexpr auto operator|(T &&v, details::dummy_##x##O1T<TEMPLATE_ARGS1> dummy)                                                                                                               \
    {                                                                                                                                                                                            \
        return dummy.template operator()(std::forward<T>(v));                                                                                                                                    \
    }                                                                                                                                                                                            \
    template <DEC_TEMPLATE_ARGS2, typename T>                                                                                                                                                    \
    constexpr auto operator|(T &&v, details::dummy_##x##O2T<TEMPLATE_ARGS2> dummy)                                                                                                               \
    {                                                                                                                                                                                            \
        return dummy.template operator()(std::forward<T>(v));                                                                                                                                    \
    }                                                                                                                                                                                            \
    template <DEC_TEMPLATE_ARGS3, typename T>                                                                                                                                                    \
    constexpr auto operator|(T &&v, details::dummy_##x##O3T<TEMPLATE_ARGS3> dummy)                                                                                                               \
    {                                                                                                                                                                                            \
        return dummy.template operator()(std::forward<T>(v));                                                                                                                                    \
    }

#define CPIE_MPL_PIPES_DEF_WITH_TARGS(name, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS)   \
    CPIE_MPL_PIPES_DEF_DUMMY_WITH_TARGS(name, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS) \
    CPIE_MPL_PIPES_DEF_FUNC_WITH_TARGS(name, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS)  \
    CPIE_MPL_PIPES_DEF_PIPE_WITH_TARGS(name, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS)

#define CPIE_MPL_PIPES_DEF_WITH_TARGS_FN(name, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS, DEC_TEMPLATE_FUNC, FUNC)   \
    CPIE_MPL_PIPES_DEF_DUMMY_WITH_TARGS_FN(name, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS, DEC_TEMPLATE_FUNC, FUNC) \
    CPIE_MPL_PIPES_DEF_FUNC_WITH_TARGS_FN(name, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS, DEC_TEMPLATE_FUNC, FUNC)  \
    CPIE_MPL_PIPES_DEF_PIPE_WITH_TARGS_FN(name, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS, DEC_TEMPLATE_FUNC, FUNC)

#define CPIE_MPL_PIPES_DEF_O1_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1)   \
    CPIE_MPL_PIPES_DEF_DUMMY_O1_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1) \
    CPIE_MPL_PIPES_DEF_FUNC_O1_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1)  \
    CPIE_MPL_PIPES_DEF_PIPE_O1_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1)

#define CPIE_MPL_PIPES_DEF_O2_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2)   \
    CPIE_MPL_PIPES_DEF_DUMMY_O2_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2) \
    CPIE_MPL_PIPES_DEF_FUNC_O2_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2)  \
    CPIE_MPL_PIPES_DEF_PIPE_O2_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2)

#define CPIE_MPL_PIPES_DEF_O3_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2, DEC_TEMPLATE_ARGS3, TEMPLATE_ARGS3)   \
    CPIE_MPL_PIPES_DEF_DUMMY_O3_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2, DEC_TEMPLATE_ARGS3, TEMPLATE_ARGS3) \
    CPIE_MPL_PIPES_DEF_FUNC_O3_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2, DEC_TEMPLATE_ARGS3, TEMPLATE_ARGS3)  \
    CPIE_MPL_PIPES_DEF_PIPE_O3_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2, DEC_TEMPLATE_ARGS3, TEMPLATE_ARGS3)

#define CPIE_MPL_PIPES_DEF_XV_WITH_TARGS(name, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS)                              \
    CPIE_MPL_PIPES_DEF_WITH_TARGS(v_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS), CPIE_MACRO_ARG(TEMPLATE_ARGS)) \
    CPIE_MPL_PIPES_DEF_WITH_TARGS(x_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS), CPIE_MACRO_ARG(TEMPLATE_ARGS))

#define CPIE_MPL_PIPES_DEF_XV_O1_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1)                                                              \
    CPIE_MPL_PIPES_DEF_O1_WITH_TARGS(v_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS0), CPIE_MACRO_ARG(TEMPLATE_ARGS0), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS1), CPIE_MACRO_ARG(TEMPLATE_ARGS1)) \
    CPIE_MPL_PIPES_DEF_O1_WITH_TARGS(x_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS0), CPIE_MACRO_ARG(TEMPLATE_ARGS0), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS1), CPIE_MACRO_ARG(TEMPLATE_ARGS1))

#define CPIE_MPL_PIPES_DEF_XV_O2_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2)                                                                                              \
    CPIE_MPL_PIPES_DEF_O2_WITH_TARGS(v_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS0), CPIE_MACRO_ARG(TEMPLATE_ARGS0), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS1), CPIE_MACRO_ARG(TEMPLATE_ARGS1), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS2), CPIE_MACRO_ARG(TEMPLATE_ARGS2)) \
    CPIE_MPL_PIPES_DEF_O2_WITH_TARGS(x_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS0), CPIE_MACRO_ARG(TEMPLATE_ARGS0), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS1), CPIE_MACRO_ARG(TEMPLATE_ARGS1), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS2), CPIE_MACRO_ARG(TEMPLATE_ARGS2))

#define CPIE_MPL_PIPES_DEF_XV_O3_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2, DEC_TEMPLATE_ARGS3, TEMPLATE_ARGS3)                                                                                                                              \
    CPIE_MPL_PIPES_DEF_O3_WITH_TARGS(v_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS0), CPIE_MACRO_ARG(TEMPLATE_ARGS0), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS1), CPIE_MACRO_ARG(TEMPLATE_ARGS1), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS2), CPIE_MACRO_ARG(TEMPLATE_ARGS2), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS3), CPIE_MACRO_ARG(TEMPLATE_ARGS3)) \
    CPIE_MPL_PIPES_DEF_O3_WITH_TARGS(x_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS0), CPIE_MACRO_ARG(TEMPLATE_ARGS0), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS1), CPIE_MACRO_ARG(TEMPLATE_ARGS1), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS2), CPIE_MACRO_ARG(TEMPLATE_ARGS2), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS3), CPIE_MACRO_ARG(TEMPLATE_ARGS3))

#pragma endregion

#endif