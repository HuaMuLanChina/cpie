#ifndef CPIE_MPL_TENSOR_VIEWS_VIEW_PIPES_HXX
#define CPIE_MPL_TENSOR_VIEWS_VIEW_PIPES_HXX

#pragma region no template args

#define CPIE_MPL_PIPES_DEC_DUMMY(x) \
    namespace details               \
    {                               \
        struct dummy_##x##T;        \
    } // namespace details

#define CPIE_MPL_PIPES_DEC_FUNC(x) \
    _NODISCARD constexpr auto x();

#define CPIE_MPL_PIPES_DEC_PIPE(x)                                         \
    template <concepts::PieTensorLike T>                                   \
    _NODISCARD constexpr auto operator|(T &, details::dummy_##x##T dummy); \
    template <concepts::PieTensorLike T>                                   \
    constexpr auto operator|(T &&, details::dummy_##x##T dummy) = delete;

#define CPIE_MPL_PIPES_DEC_CONST_PIPE(x)                                         \
    template <concepts::PieTensorLike T>                                         \
    _NODISCARD constexpr auto operator|(const T &, details::dummy_##x##T dummy); \
    template <concepts::PieTensorLike T>                                         \
    constexpr auto operator|(T &&, details::dummy_##x##T dummy) = delete;

#define CPIE_MPL_PIPES_DEC(name)   \
    CPIE_MPL_PIPES_DEC_DUMMY(name) \
    CPIE_MPL_PIPES_DEC_FUNC(name)  \
    CPIE_MPL_PIPES_DEC_PIPE(name)

#define CPIE_MPL_PIPES_CONST_DEC(name) \
    CPIE_MPL_PIPES_DEC_DUMMY(name)     \
    CPIE_MPL_PIPES_DEC_FUNC(name)      \
    CPIE_MPL_PIPES_DEC_CONST_PIPE(name)

#define CPIE_MPL_PIPES_DEC_XV(name) \
    CPIE_MPL_PIPES_DEC(v_##name)    \
    CPIE_MPL_PIPES_CONST_DEC(x_##name)

#define CPIE_MPL_PIPES_DEF_DUMMY(x)                    \
    namespace details                                  \
    {                                                  \
        struct dummy_##x##T                            \
        {                                              \
            template <concepts::PieTensorLike T>       \
            _NODISCARD constexpr auto operator()(T &v) \
            {                                          \
                return cpie::mpl::x(v);                \
            }                                          \
        };                                             \
    }

#define CPIE_MPL_PIPES_DEF_CONST_DUMMY(x)                          \
    namespace details                                              \
    {                                                              \
        struct dummy_##x##T                                        \
        {                                                          \
            template <concepts::PieTensorLike T>                   \
            _NODISCARD constexpr auto operator()(const T &v) const \
            {                                                      \
                return cpie::mpl::x(v);                            \
            }                                                      \
        };                                                         \
    }

#define CPIE_MPL_PIPES_DEF_FUNC(x)      \
    constexpr auto x()                  \
    {                                   \
        return details::dummy_##x##T{}; \
    }

#define CPIE_MPL_PIPES_DEF_PIPE(x)                              \
    template <concepts::PieTensorLike T>                        \
    constexpr auto operator|(T &v, details::dummy_##x##T dummy) \
    {                                                           \
        return dummy.template operator()(v);                    \
    }

#define CPIE_MPL_PIPES_DEF_CONST_PIPE(x)                              \
    template <concepts::PieTensorLike T>                              \
    constexpr auto operator|(const T &v, details::dummy_##x##T dummy) \
    {                                                                 \
        return dummy.template operator()(v);                          \
    }

#define CPIE_MPL_PIPES_DEF(name)   \
    CPIE_MPL_PIPES_DEF_DUMMY(name) \
    CPIE_MPL_PIPES_DEF_FUNC(name)  \
    CPIE_MPL_PIPES_DEF_PIPE(name)

#define CPIE_MPL_PIPES_CONST_DEF(name)   \
    CPIE_MPL_PIPES_DEF_CONST_DUMMY(name) \
    CPIE_MPL_PIPES_DEF_FUNC(name)        \
    CPIE_MPL_PIPES_DEF_CONST_PIPE(name)

#define CPIE_MPL_PIPES_DEF_XV(name) \
    CPIE_MPL_PIPES_DEF(v_##name)    \
    CPIE_MPL_PIPES_CONST_DEF(x_##name)

#pragma endregion

#pragma region binary short cuts

#define CPIE_MPL_PIPES_BINARY_DEC_DUMMY(x, DEC_TEMPLATE_ARGS)     \
    namespace details                                             \
    {                                                             \
        template <DEC_TEMPLATE_ARGS, concepts::PieTensorLike RHT> \
        struct dummy_##x##T;                                      \
    } // namespace details

#define CPIE_MPL_PIPES_BINARY_DEC_FUNC(x, DEC_TEMPLATE_ARGS)  \
    template <DEC_TEMPLATE_ARGS, concepts::PieTensorLike RHT> \
    _NODISCARD constexpr auto x(const RHT &);                 \
    template <DEC_TEMPLATE_ARGS, concepts::PieTensorLike RHT> \
    constexpr auto x(RHT &&) = delete;

#define CPIE_MPL_PIPES_BINARY_DEC_PIPE(x, DEC_TEMPLATE_ARGS)                                               \
    template <DEC_TEMPLATE_ARGS, concepts::PieTensorLike LHT, concepts::PieTensorLike RHT>                 \
    _NODISCARD constexpr auto operator|(const LHT &, details::dummy_##x##T<DEC_TEMPLATE_ARGS, RHT> dummy); \
    template <DEC_TEMPLATE_ARGS, concepts::PieTensorLike LHT, concepts::PieTensorLike RHT>                 \
    constexpr auto operator|(LHT &&, details::dummy_##x##T<DEC_TEMPLATE_ARGS, RHT> dummy) = delete;

#define CPIE_MPL_PIPES_BINARY_DEC(name, DEC_TEMPLATE_ARGS)   \
    CPIE_MPL_PIPES_BINARY_DEC_DUMMY(name, DEC_TEMPLATE_ARGS) \
    CPIE_MPL_PIPES_BINARY_DEC_FUNC(name, DEC_TEMPLATE_ARGS)  \
    CPIE_MPL_PIPES_BINARY_DEC_PIPE(name, DEC_TEMPLATE_ARGS)

#define CPIE_MPL_PIPES_BINARY_DEF_DUMMY(x, DEC_TEMPLATE_ARGS)          \
    namespace details                                                  \
    {                                                                  \
        template <DEC_TEMPLATE_ARGS, concepts::PieTensorLike RHT>      \
        struct dummy_##x##T                                            \
        {                                                              \
            const RHT &another;                                        \
            template <concepts::PieTensorLike LHT>                     \
            _NODISCARD constexpr auto operator()(const LHT &lhs) const \
            {                                                          \
                return cpie::mpl::x(lhs, another);                     \
            }                                                          \
        };                                                             \
    }

#define CPIE_MPL_PIPES_BINARY_DEF_FUNC(x, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS) \
    template <DEC_TEMPLATE_ARGS, concepts::PieTensorLike RHT>               \
    constexpr auto x(const RHT &rhs)                                        \
    {                                                                       \
        return details::dummy_##x##T<TEMPLATE_ARGS, RHT>{rhs};              \
    }

#define CPIE_MPL_PIPES_BINARY_DEF_PIPE(x, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS)                \
    template <DEC_TEMPLATE_ARGS, concepts::PieTensorLike LHT, concepts::PieTensorLike RHT> \
    constexpr auto operator|(const T &v, details::dummy_##x##T<TEMPLATE_ARGS, RHT> dummy)  \
    {                                                                                      \
        return dummy.template operator()(v);                                               \
    }

#define CPIE_MPL_PIPES_BINARY_DEF(name, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS)  \
    CPIE_MPL_PIPES_BINARY_DEF_DUMMY(name, DEC_TEMPLATE_ARGS)               \
    CPIE_MPL_PIPES_BINARY_DEF_FUNC(name, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS) \
    CPIE_MPL_PIPES_BINARY_DEF_PIPE(name, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS)
#pragma endregion

#pragma region with template args

#define CPIE_MPL_PIPES_DEC_DUMMY_WITH_TARGS(x, DEC_TEMPLATE_ARGS) \
    namespace details                                             \
    {                                                             \
        template <DEC_TEMPLATE_ARGS>                              \
        struct dummy_##x##T;                                      \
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

#define CPIE_MPL_PIPES_DEC_PIPE_WITH_TARGS(x, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS)           \
    template <DEC_TEMPLATE_ARGS, concepts::PieTensorLike T>                               \
    _NODISCARD constexpr auto operator|(T &, details::dummy_##x##T<TEMPLATE_ARGS> dummy); \
    template <DEC_TEMPLATE_ARGS, concepts::PieTensorLike T>                               \
    constexpr auto operator|(T &&, details::dummy_##x##T<TEMPLATE_ARGS> dummy) = delete;

#define CPIE_MPL_PIPES_DEC_PIPE_O1_WITH_TARGS(x, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1) \
    template <DEC_TEMPLATE_ARGS0, concepts::PieTensorLike T>                                                             \
    _NODISCARD constexpr auto operator|(T &, details::dummy_##x##T<TEMPLATE_ARGS0> dummy);                               \
    template <DEC_TEMPLATE_ARGS1, concepts::PieTensorLike T>                                                             \
    _NODISCARD constexpr auto operator|(T &, details::dummy_##x##O1T<TEMPLATE_ARGS1> dummy);                             \
    template <DEC_TEMPLATE_ARGS0, concepts::PieTensorLike T>                                                             \
    constexpr auto operator|(T &&, details::dummy_##x##T<TEMPLATE_ARGS0> dummy) = delete;                                \
    template <DEC_TEMPLATE_ARGS1, concepts::PieTensorLike T>                                                             \
    constexpr auto operator|(T &&, details::dummy_##x##O1T<TEMPLATE_ARGS1> dummy) = delete;

#define CPIE_MPL_PIPES_DEC_PIPE_O2_WITH_TARGS(x, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2) \
    template <DEC_TEMPLATE_ARGS0, concepts::PieTensorLike T>                                                                                                 \
    _NODISCARD constexpr auto operator|(T &, details::dummy_##x##T<TEMPLATE_ARGS0> dummy);                                                                   \
    template <DEC_TEMPLATE_ARGS1, concepts::PieTensorLike T>                                                                                                 \
    _NODISCARD constexpr auto operator|(T &, details::dummy_##x##O1T<TEMPLATE_ARGS1> dummy);                                                                 \
    template <DEC_TEMPLATE_ARGS2, concepts::PieTensorLike T>                                                                                                 \
    _NODISCARD constexpr auto operator|(T &, details::dummy_##x##O2T<TEMPLATE_ARGS2> dummy);                                                                 \
    template <DEC_TEMPLATE_ARGS0, concepts::PieTensorLike T>                                                                                                 \
    constexpr auto operator|(T &&, details::dummy_##x##T<TEMPLATE_ARGS0> dummy) = delete;                                                                    \
    template <DEC_TEMPLATE_ARGS1, concepts::PieTensorLike T>                                                                                                 \
    constexpr auto operator|(T &&, details::dummy_##x##O1T<TEMPLATE_ARGS1> dummy) = delete;                                                                  \
    template <DEC_TEMPLATE_ARGS2, concepts::PieTensorLike T>                                                                                                 \
    constexpr auto operator|(T &&, details::dummy_##x##O2T<TEMPLATE_ARGS2> dummy) = delete;

#define CPIE_MPL_PIPES_DEC_PIPE_O3_WITH_TARGS(x, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2, DEC_TEMPLATE_ARGS3, TEMPLATE_ARGS3) \
    template <DEC_TEMPLATE_ARGS0, concepts::PieTensorLike T>                                                                                                                                     \
    _NODISCARD constexpr auto operator|(T &, details::dummy_##x##T<TEMPLATE_ARGS0> dummy);                                                                                                       \
    template <DEC_TEMPLATE_ARGS1, concepts::PieTensorLike T>                                                                                                                                     \
    _NODISCARD constexpr auto operator|(T &, details::dummy_##x##O1T<TEMPLATE_ARGS1> dummy);                                                                                                     \
    template <DEC_TEMPLATE_ARGS2, concepts::PieTensorLike T>                                                                                                                                     \
    _NODISCARD constexpr auto operator|(T &, details::dummy_##x##O2T<TEMPLATE_ARGS2> dummy);                                                                                                     \
    template <DEC_TEMPLATE_ARGS3, concepts::PieTensorLike T>                                                                                                                                     \
    _NODISCARD constexpr auto operator|(T &, details::dummy_##x##O3T<TEMPLATE_ARGS3> dummy);                                                                                                     \
    template <DEC_TEMPLATE_ARGS0, concepts::PieTensorLike T>                                                                                                                                     \
    constexpr auto operator|(T &&, details::dummy_##x##T<TEMPLATE_ARGS0> dummy) = delete;                                                                                                        \
    template <DEC_TEMPLATE_ARGS1, concepts::PieTensorLike T>                                                                                                                                     \
    constexpr auto operator|(T &&, details::dummy_##x##O1T<TEMPLATE_ARGS1> dummy) = delete;                                                                                                      \
    template <DEC_TEMPLATE_ARGS2, concepts::PieTensorLike T>                                                                                                                                     \
    constexpr auto operator|(T &&, details::dummy_##x##O2T<TEMPLATE_ARGS2> dummy) = delete;                                                                                                      \
    template <DEC_TEMPLATE_ARGS3, concepts::PieTensorLike T>                                                                                                                                     \
    constexpr auto operator|(T &&, details::dummy_##x##O3T<TEMPLATE_ARGS3> dummy) = delete;

#define CPIE_MPL_PIPES_DEC_CONST_PIPE_WITH_TARGS(x, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS)           \
    template <DEC_TEMPLATE_ARGS, concepts::PieTensorLike T>                                     \
    _NODISCARD constexpr auto operator|(const T &, details::dummy_##x##T<TEMPLATE_ARGS> dummy); \
    template <DEC_TEMPLATE_ARGS, concepts::PieTensorLike T>                                     \
    constexpr auto operator|(T &&, details::dummy_##x##T<TEMPLATE_ARGS> dummy) = delete;

#define CPIE_MPL_PIPES_DEC_CONST_PIPE_O1_WITH_TARGS(x, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1) \
    template <DEC_TEMPLATE_ARGS0, concepts::PieTensorLike T>                                                                   \
    _NODISCARD constexpr auto operator|(const T &, details::dummy_##x##T<TEMPLATE_ARGS0> dummy);                               \
    template <DEC_TEMPLATE_ARGS1, concepts::PieTensorLike T>                                                                   \
    _NODISCARD constexpr auto operator|(const T &, details::dummy_##x##O1T<TEMPLATE_ARGS1> dummy);                             \
    template <DEC_TEMPLATE_ARGS0, concepts::PieTensorLike T>                                                                   \
    constexpr auto operator|(T &&, details::dummy_##x##T<TEMPLATE_ARGS0> dummy) = delete;                                      \
    template <DEC_TEMPLATE_ARGS1, concepts::PieTensorLike T>                                                                   \
    constexpr auto operator|(T &&, details::dummy_##x##O1T<TEMPLATE_ARGS1> dummy) = delete;

#define CPIE_MPL_PIPES_DEC_CONST_PIPE_O2_WITH_TARGS(x, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2) \
    template <DEC_TEMPLATE_ARGS0, concepts::PieTensorLike T>                                                                                                       \
    _NODISCARD constexpr auto operator|(const T &, details::dummy_##x##T<TEMPLATE_ARGS0> dummy);                                                                   \
    template <DEC_TEMPLATE_ARGS1, concepts::PieTensorLike T>                                                                                                       \
    _NODISCARD constexpr auto operator|(const T &, details::dummy_##x##O1T<TEMPLATE_ARGS1> dummy);                                                                 \
    template <DEC_TEMPLATE_ARGS2, concepts::PieTensorLike T>                                                                                                       \
    _NODISCARD constexpr auto operator|(const T &, details::dummy_##x##O2T<TEMPLATE_ARGS2> dummy);                                                                 \
    template <DEC_TEMPLATE_ARGS0, concepts::PieTensorLike T>                                                                                                       \
    constexpr auto operator|(T &&, details::dummy_##x##T<TEMPLATE_ARGS0> dummy) = delete;                                                                          \
    template <DEC_TEMPLATE_ARGS1, concepts::PieTensorLike T>                                                                                                       \
    constexpr auto operator|(T &&, details::dummy_##x##O1T<TEMPLATE_ARGS1> dummy) = delete;                                                                        \
    template <DEC_TEMPLATE_ARGS2, concepts::PieTensorLike T>                                                                                                       \
    constexpr auto operator|(T &&, details::dummy_##x##O2T<TEMPLATE_ARGS2> dummy) = delete;

#define CPIE_MPL_PIPES_DEC_CONST_PIPE_O3_WITH_TARGS(x, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2, DEC_TEMPLATE_ARGS3, TEMPLATE_ARGS3) \
    template <DEC_TEMPLATE_ARGS0, concepts::PieTensorLike T>                                                                                                                                           \
    _NODISCARD constexpr auto operator|(const T &, details::dummy_##x##T<TEMPLATE_ARGS0> dummy);                                                                                                       \
    template <DEC_TEMPLATE_ARGS1, concepts::PieTensorLike T>                                                                                                                                           \
    _NODISCARD constexpr auto operator|(const T &, details::dummy_##x##O1T<TEMPLATE_ARGS1> dummy);                                                                                                     \
    template <DEC_TEMPLATE_ARGS2, concepts::PieTensorLike T>                                                                                                                                           \
    _NODISCARD constexpr auto operator|(const T &, details::dummy_##x##O2T<TEMPLATE_ARGS2> dummy);                                                                                                     \
    template <DEC_TEMPLATE_ARGS3, concepts::PieTensorLike T>                                                                                                                                           \
    _NODISCARD constexpr auto operator|(const T &, details::dummy_##x##O3T<TEMPLATE_ARGS3> dummy);                                                                                                     \
    template <DEC_TEMPLATE_ARGS0, concepts::PieTensorLike T>                                                                                                                                           \
    constexpr auto operator|(T &&, details::dummy_##x##T<TEMPLATE_ARGS0> dummy) = delete;                                                                                                              \
    template <DEC_TEMPLATE_ARGS1, concepts::PieTensorLike T>                                                                                                                                           \
    constexpr auto operator|(T &&, details::dummy_##x##O1T<TEMPLATE_ARGS1> dummy) = delete;                                                                                                            \
    template <DEC_TEMPLATE_ARGS2, concepts::PieTensorLike T>                                                                                                                                           \
    constexpr auto operator|(T &&, details::dummy_##x##O2T<TEMPLATE_ARGS2> dummy) = delete;                                                                                                            \
    template <DEC_TEMPLATE_ARGS3, concepts::PieTensorLike T>                                                                                                                                           \
    constexpr auto operator|(T &&, details::dummy_##x##O3T<TEMPLATE_ARGS3> dummy) = delete;

#define CPIE_MPL_PIPES_DEC_WITH_TARGS(name, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS) \
    CPIE_MPL_PIPES_DEC_DUMMY_WITH_TARGS(name, DEC_TEMPLATE_ARGS)              \
    CPIE_MPL_PIPES_DEC_FUNC_WITH_TARGS(name, DEC_TEMPLATE_ARGS)               \
    CPIE_MPL_PIPES_DEC_PIPE_WITH_TARGS(name, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS)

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

#define CPIE_MPL_PIPES_CONST_DEC_WITH_TARGS(name, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS) \
    CPIE_MPL_PIPES_DEC_DUMMY_WITH_TARGS(name, DEC_TEMPLATE_ARGS)                    \
    CPIE_MPL_PIPES_DEC_FUNC_WITH_TARGS(name, DEC_TEMPLATE_ARGS)                     \
    CPIE_MPL_PIPES_DEC_CONST_PIPE_WITH_TARGS(name, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS)

#define CPIE_MPL_PIPES_CONST_DEC_O1_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1) \
    CPIE_MPL_PIPES_DEC_DUMMY_O1_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1)                                     \
    CPIE_MPL_PIPES_DEC_FUNC_O1_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1)                                      \
    CPIE_MPL_PIPES_DEC_CONST_PIPE_O1_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1)

#define CPIE_MPL_PIPES_CONST_DEC_O2_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2) \
    CPIE_MPL_PIPES_DEC_DUMMY_O2_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2)                                                     \
    CPIE_MPL_PIPES_DEC_FUNC_O2_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2)                                                      \
    CPIE_MPL_PIPES_DEC_CONST_PIPE_O2_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2)

#define CPIE_MPL_PIPES_CONST_DEC_O3_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2, DEC_TEMPLATE_ARGS3, TEMPLATE_ARGS3) \
    CPIE_MPL_PIPES_DEC_DUMMY_O3_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, DEC_TEMPLATE_ARGS3)                                                                     \
    CPIE_MPL_PIPES_DEC_FUNC_O3_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, DEC_TEMPLATE_ARGS3)                                                                      \
    CPIE_MPL_PIPES_DEC_CONST_PIPE_O3_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2, DEC_TEMPLATE_ARGS3, TEMPLATE_ARGS3)

#define CPIE_MPL_PIPES_DEC_XV_WITH_TARGS(name, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS)                              \
    CPIE_MPL_PIPES_DEC_WITH_TARGS(v_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS), CPIE_MACRO_ARG(TEMPLATE_ARGS)) \
    CPIE_MPL_PIPES_CONST_DEC_WITH_TARGS(x_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS), CPIE_MACRO_ARG(TEMPLATE_ARGS))

#define CPIE_MPL_PIPES_DEC_XV_O1_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1)                                                              \
    CPIE_MPL_PIPES_DEC_O1_WITH_TARGS(v_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS0), CPIE_MACRO_ARG(TEMPLATE_ARGS0), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS1), CPIE_MACRO_ARG(TEMPLATE_ARGS1)) \
    CPIE_MPL_PIPES_CONST_DEC_O1_WITH_TARGS(x_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS0), CPIE_MACRO_ARG(TEMPLATE_ARGS0), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS1), CPIE_MACRO_ARG(TEMPLATE_ARGS1))

#define CPIE_MPL_PIPES_DEC_XV_O2_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2)                                                                                              \
    CPIE_MPL_PIPES_DEC_O2_WITH_TARGS(v_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS0), CPIE_MACRO_ARG(TEMPLATE_ARGS0), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS1), CPIE_MACRO_ARG(TEMPLATE_ARGS1), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS2), CPIE_MACRO_ARG(TEMPLATE_ARGS2)) \
    CPIE_MPL_PIPES_CONST_DEC_O2_WITH_TARGS(x_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS0), CPIE_MACRO_ARG(TEMPLATE_ARGS0), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS1), CPIE_MACRO_ARG(TEMPLATE_ARGS1), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS2), CPIE_MACRO_ARG(TEMPLATE_ARGS2))

#define CPIE_MPL_PIPES_DEC_XV_O3_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2, DEC_TEMPLATE_ARGS3, TEMPLATE_ARGS3)                                                                                                                              \
    CPIE_MPL_PIPES_DEC_O3_WITH_TARGS(v_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS0), CPIE_MACRO_ARG(TEMPLATE_ARGS0), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS1), CPIE_MACRO_ARG(TEMPLATE_ARGS1), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS2), CPIE_MACRO_ARG(TEMPLATE_ARGS2), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS3), CPIE_MACRO_ARG(TEMPLATE_ARGS3)) \
    CPIE_MPL_PIPES_CONST_DEC_O3_WITH_TARGS(x_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS0), CPIE_MACRO_ARG(TEMPLATE_ARGS0), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS1), CPIE_MACRO_ARG(TEMPLATE_ARGS1), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS2), CPIE_MACRO_ARG(TEMPLATE_ARGS2), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS3), CPIE_MACRO_ARG(TEMPLATE_ARGS3))

#define CPIE_MPL_PIPES_DEF_DUMMY_WITH_TARGS(x, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS) \
    namespace details                                                            \
    {                                                                            \
        template <DEC_TEMPLATE_ARGS>                                             \
        struct dummy_##x##T                                                      \
        {                                                                        \
            template <concepts::PieTensorLike T>                                 \
            _NODISCARD constexpr auto operator()(T &v)                           \
            {                                                                    \
                return cpie::mpl::x<TEMPLATE_ARGS>(v);                           \
            }                                                                    \
        };                                                                       \
    }

#define CPIE_MPL_PIPES_DEF_DUMMY_O1_WITH_TARGS(x, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1) \
    namespace details                                                                                                     \
    {                                                                                                                     \
        template <DEC_TEMPLATE_ARGS0>                                                                                     \
        struct dummy_##x##T                                                                                               \
        {                                                                                                                 \
            template <concepts::PieTensorLike T>                                                                          \
            _NODISCARD constexpr auto operator()(T &v)                                                                    \
            {                                                                                                             \
                return cpie::mpl::x<TEMPLATE_ARGS0>(v);                                                                   \
            }                                                                                                             \
        };                                                                                                                \
        template <DEC_TEMPLATE_ARGS1>                                                                                     \
        struct dummy_##x##O1T                                                                                             \
        {                                                                                                                 \
            template <concepts::PieTensorLike T>                                                                          \
            _NODISCARD constexpr auto operator()(T &v)                                                                    \
            {                                                                                                             \
                return cpie::mpl::x<TEMPLATE_ARGS1>(v);                                                                   \
            }                                                                                                             \
        };                                                                                                                \
    }

#define CPIE_MPL_PIPES_DEF_DUMMY_O2_WITH_TARGS(x, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2) \
    namespace details                                                                                                                                         \
    {                                                                                                                                                         \
        template <DEC_TEMPLATE_ARGS0>                                                                                                                         \
        struct dummy_##x##T                                                                                                                                   \
        {                                                                                                                                                     \
            template <concepts::PieTensorLike T>                                                                                                              \
            _NODISCARD constexpr auto operator()(T &v)                                                                                                        \
            {                                                                                                                                                 \
                return cpie::mpl::x<TEMPLATE_ARGS0>(v);                                                                                                       \
            }                                                                                                                                                 \
        };                                                                                                                                                    \
        template <DEC_TEMPLATE_ARGS1>                                                                                                                         \
        struct dummy_##x##O1T                                                                                                                                 \
        {                                                                                                                                                     \
            template <concepts::PieTensorLike T>                                                                                                              \
            _NODISCARD constexpr auto operator()(T &v)                                                                                                        \
            {                                                                                                                                                 \
                return cpie::mpl::x<TEMPLATE_ARGS1>(v);                                                                                                       \
            }                                                                                                                                                 \
        };                                                                                                                                                    \
        template <DEC_TEMPLATE_ARGS2>                                                                                                                         \
        struct dummy_##x##O2T                                                                                                                                 \
        {                                                                                                                                                     \
            template <concepts::PieTensorLike T>                                                                                                              \
            _NODISCARD constexpr auto operator()(T &v)                                                                                                        \
            {                                                                                                                                                 \
                return cpie::mpl::x<TEMPLATE_ARGS2>(v);                                                                                                       \
            }                                                                                                                                                 \
        };                                                                                                                                                    \
    }

#define CPIE_MPL_PIPES_DEF_DUMMY_O3_WITH_TARGS(x, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2, DEC_TEMPLATE_ARGS3, TEMPLATE_ARGS3) \
    namespace details                                                                                                                                                                             \
    {                                                                                                                                                                                             \
        template <DEC_TEMPLATE_ARGS0>                                                                                                                                                             \
        struct dummy_##x##T                                                                                                                                                                       \
        {                                                                                                                                                                                         \
            template <concepts::PieTensorLike T>                                                                                                                                                  \
            _NODISCARD constexpr auto operator()(T &v)                                                                                                                                            \
            {                                                                                                                                                                                     \
                return cpie::mpl::x<TEMPLATE_ARGS0>(v);                                                                                                                                           \
            }                                                                                                                                                                                     \
        };                                                                                                                                                                                        \
        template <DEC_TEMPLATE_ARGS1>                                                                                                                                                             \
        struct dummy_##x##O1T                                                                                                                                                                     \
        {                                                                                                                                                                                         \
            template <concepts::PieTensorLike T>                                                                                                                                                  \
            _NODISCARD constexpr auto operator()(T &v)                                                                                                                                            \
            {                                                                                                                                                                                     \
                return cpie::mpl::x<TEMPLATE_ARGS1>(v);                                                                                                                                           \
            }                                                                                                                                                                                     \
        };                                                                                                                                                                                        \
        template <DEC_TEMPLATE_ARGS2>                                                                                                                                                             \
        struct dummy_##x##O2T                                                                                                                                                                     \
        {                                                                                                                                                                                         \
            template <concepts::PieTensorLike T>                                                                                                                                                  \
            _NODISCARD constexpr auto operator()(T &v)                                                                                                                                            \
            {                                                                                                                                                                                     \
                return cpie::mpl::x<TEMPLATE_ARGS2>(v);                                                                                                                                           \
            }                                                                                                                                                                                     \
        };                                                                                                                                                                                        \
        template <DEC_TEMPLATE_ARGS3>                                                                                                                                                             \
        struct dummy_##x##O3T                                                                                                                                                                     \
        {                                                                                                                                                                                         \
            template <concepts::PieTensorLike T>                                                                                                                                                  \
            _NODISCARD constexpr auto operator()(T &v)                                                                                                                                            \
            {                                                                                                                                                                                     \
                return cpie::mpl::x<TEMPLATE_ARGS3>(v);                                                                                                                                           \
            }                                                                                                                                                                                     \
        };                                                                                                                                                                                        \
    }

#define CPIE_MPL_PIPES_DEF_CONST_DUMMY_WITH_TARGS(x, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS) \
    namespace details                                                                  \
    {                                                                                  \
        template <DEC_TEMPLATE_ARGS>                                                   \
        struct dummy_##x##T                                                            \
        {                                                                              \
            template <concepts::PieTensorLike T>                                       \
            _NODISCARD constexpr auto operator()(const T &v) const                     \
            {                                                                          \
                return cpie::mpl::x<TEMPLATE_ARGS>(v);                                 \
            }                                                                          \
        };                                                                             \
    }

#define CPIE_MPL_PIPES_DEF_CONST_DUMMY_O1_WITH_TARGS(x, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1) \
    namespace details                                                                                                           \
    {                                                                                                                           \
        template <DEC_TEMPLATE_ARGS0>                                                                                           \
        struct dummy_##x##T                                                                                                     \
        {                                                                                                                       \
            template <concepts::PieTensorLike T>                                                                                \
            _NODISCARD constexpr auto operator()(const T &v)                                                                    \
            {                                                                                                                   \
                return cpie::mpl::x<TEMPLATE_ARGS0>(v);                                                                         \
            }                                                                                                                   \
        };                                                                                                                      \
        template <DEC_TEMPLATE_ARGS1>                                                                                           \
        struct dummy_##x##O1T                                                                                                   \
        {                                                                                                                       \
            template <concepts::PieTensorLike T>                                                                                \
            _NODISCARD constexpr auto operator()(const T &v)                                                                    \
            {                                                                                                                   \
                return cpie::mpl::x<TEMPLATE_ARGS1>(v);                                                                         \
            }                                                                                                                   \
        };                                                                                                                      \
    }

#define CPIE_MPL_PIPES_DEF_CONST_DUMMY_O2_WITH_TARGS(x, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2) \
    namespace details                                                                                                                                               \
    {                                                                                                                                                               \
        template <DEC_TEMPLATE_ARGS0>                                                                                                                               \
        struct dummy_##x##T                                                                                                                                         \
        {                                                                                                                                                           \
            template <concepts::PieTensorLike T>                                                                                                                    \
            _NODISCARD constexpr auto operator()(const T &v)                                                                                                        \
            {                                                                                                                                                       \
                return cpie::mpl::x<TEMPLATE_ARGS0>(v);                                                                                                             \
            }                                                                                                                                                       \
        };                                                                                                                                                          \
        template <DEC_TEMPLATE_ARGS1>                                                                                                                               \
        struct dummy_##x##O1T                                                                                                                                       \
        {                                                                                                                                                           \
            template <concepts::PieTensorLike T>                                                                                                                    \
            _NODISCARD constexpr auto operator()(const T &v)                                                                                                        \
            {                                                                                                                                                       \
                return cpie::mpl::x<TEMPLATE_ARGS1>(v);                                                                                                             \
            }                                                                                                                                                       \
        };                                                                                                                                                          \
        template <DEC_TEMPLATE_ARGS2>                                                                                                                               \
        struct dummy_##x##O2T                                                                                                                                       \
        {                                                                                                                                                           \
            template <concepts::PieTensorLike T>                                                                                                                    \
            _NODISCARD constexpr auto operator()(const T &v)                                                                                                        \
            {                                                                                                                                                       \
                return cpie::mpl::x<TEMPLATE_ARGS2>(v);                                                                                                             \
            }                                                                                                                                                       \
        };                                                                                                                                                          \
    }

#define CPIE_MPL_PIPES_DEF_CONST_DUMMY_O3_WITH_TARGS(x, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2, DEC_TEMPLATE_ARGS3, TEMPLATE_ARGS3) \
    namespace details                                                                                                                                                                                   \
    {                                                                                                                                                                                                   \
        template <DEC_TEMPLATE_ARGS0>                                                                                                                                                                   \
        struct dummy_##x##T                                                                                                                                                                             \
        {                                                                                                                                                                                               \
            template <concepts::PieTensorLike T>                                                                                                                                                        \
            _NODISCARD constexpr auto operator()(const T &v)                                                                                                                                            \
            {                                                                                                                                                                                           \
                return cpie::mpl::x<TEMPLATE_ARGS0>(v);                                                                                                                                                 \
            }                                                                                                                                                                                           \
        };                                                                                                                                                                                              \
        template <DEC_TEMPLATE_ARGS1>                                                                                                                                                                   \
        struct dummy_##x##O1T                                                                                                                                                                           \
        {                                                                                                                                                                                               \
            template <concepts::PieTensorLike T>                                                                                                                                                        \
            _NODISCARD constexpr auto operator()(const T &v)                                                                                                                                            \
            {                                                                                                                                                                                           \
                return cpie::mpl::x<TEMPLATE_ARGS1>(v);                                                                                                                                                 \
            }                                                                                                                                                                                           \
        };                                                                                                                                                                                              \
        template <DEC_TEMPLATE_ARGS2>                                                                                                                                                                   \
        struct dummy_##x##O2T                                                                                                                                                                           \
        {                                                                                                                                                                                               \
            template <concepts::PieTensorLike T>                                                                                                                                                        \
            _NODISCARD constexpr auto operator()(const T &v)                                                                                                                                            \
            {                                                                                                                                                                                           \
                return cpie::mpl::x<TEMPLATE_ARGS2>(v);                                                                                                                                                 \
            }                                                                                                                                                                                           \
        };                                                                                                                                                                                              \
        template <DEC_TEMPLATE_ARGS3>                                                                                                                                                                   \
        struct dummy_##x##O3T                                                                                                                                                                           \
        {                                                                                                                                                                                               \
            template <concepts::PieTensorLike T>                                                                                                                                                        \
            _NODISCARD constexpr auto operator()(const T &v)                                                                                                                                            \
            {                                                                                                                                                                                           \
                return cpie::mpl::x<TEMPLATE_ARGS3>(v);                                                                                                                                                 \
            }                                                                                                                                                                                           \
        };                                                                                                                                                                                              \
    }

#define CPIE_MPL_PIPES_DEF_FUNC_WITH_TARGS(x, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS) \
    template <DEC_TEMPLATE_ARGS>                                                \
    constexpr auto x()                                                          \
    {                                                                           \
        return details::dummy_##x##T<TEMPLATE_ARGS>{};                          \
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
    template <DEC_TEMPLATE_ARGS, concepts::PieTensorLike T>                     \
    constexpr auto operator|(T &v, details::dummy_##x##T<TEMPLATE_ARGS> dummy)  \
    {                                                                           \
        return dummy.template operator()(v);                                    \
    }

#define CPIE_MPL_PIPES_DEF_PIPE_O1_WITH_TARGS(x, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1) \
    template <DEC_TEMPLATE_ARGS0, concepts::PieTensorLike T>                                                             \
    constexpr auto operator|(T &v, details::dummy_##x##T<TEMPLATE_ARGS0> dummy)                                          \
    {                                                                                                                    \
        return dummy.template operator()(v);                                                                             \
    }                                                                                                                    \
    template <DEC_TEMPLATE_ARGS1, concepts::PieTensorLike T>                                                             \
    constexpr auto operator|(T &v, details::dummy_##x##O1T<TEMPLATE_ARGS1> dummy)                                        \
    {                                                                                                                    \
        return dummy.template operator()(v);                                                                             \
    }

#define CPIE_MPL_PIPES_DEF_PIPE_O2_WITH_TARGS(x, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2) \
    template <DEC_TEMPLATE_ARGS0, concepts::PieTensorLike T>                                                                                                 \
    constexpr auto operator|(T &v, details::dummy_##x##T<TEMPLATE_ARGS0> dummy)                                                                              \
    {                                                                                                                                                        \
        return dummy.template operator()(v);                                                                                                                 \
    }                                                                                                                                                        \
    template <DEC_TEMPLATE_ARGS1, concepts::PieTensorLike T>                                                                                                 \
    constexpr auto operator|(T &v, details::dummy_##x##O1T<TEMPLATE_ARGS1> dummy)                                                                            \
    {                                                                                                                                                        \
        return dummy.template operator()(v);                                                                                                                 \
    }                                                                                                                                                        \
    template <DEC_TEMPLATE_ARGS2, concepts::PieTensorLike T>                                                                                                 \
    constexpr auto operator|(T &v, details::dummy_##x##O2T<TEMPLATE_ARGS2> dummy)                                                                            \
    {                                                                                                                                                        \
        return dummy.template operator()(v);                                                                                                                 \
    }

#define CPIE_MPL_PIPES_DEF_PIPE_O3_WITH_TARGS(x, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2, DEC_TEMPLATE_ARGS3, TEMPLATE_ARGS3) \
    template <DEC_TEMPLATE_ARGS0, concepts::PieTensorLike T>                                                                                                                                     \
    constexpr auto operator|(T &v, details::dummy_##x##T<TEMPLATE_ARGS0> dummy)                                                                                                                  \
    {                                                                                                                                                                                            \
        return dummy.template operator()(v);                                                                                                                                                     \
    }                                                                                                                                                                                            \
    template <DEC_TEMPLATE_ARGS1, concepts::PieTensorLike T>                                                                                                                                     \
    constexpr auto operator|(T &v, details::dummy_##x##O1T<TEMPLATE_ARGS1> dummy)                                                                                                                \
    {                                                                                                                                                                                            \
        return dummy.template operator()(v);                                                                                                                                                     \
    }                                                                                                                                                                                            \
    template <DEC_TEMPLATE_ARGS2, concepts::PieTensorLike T>                                                                                                                                     \
    constexpr auto operator|(T &v, details::dummy_##x##O2T<TEMPLATE_ARGS2> dummy)                                                                                                                \
    {                                                                                                                                                                                            \
        return dummy.template operator()(v);                                                                                                                                                     \
    }                                                                                                                                                                                            \
    template <DEC_TEMPLATE_ARGS3, concepts::PieTensorLike T>                                                                                                                                     \
    constexpr auto operator|(T &v, details::dummy_##x##O3T<TEMPLATE_ARGS3> dummy)                                                                                                                \
    {                                                                                                                                                                                            \
        return dummy.template operator()(v);                                                                                                                                                     \
    }

#define CPIE_MPL_PIPES_DEF_CONST_PIPE_WITH_TARGS(x, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS) \
    template <DEC_TEMPLATE_ARGS, concepts::PieTensorLike T>                           \
    constexpr auto operator|(const T &v, details::dummy_##x##T<TEMPLATE_ARGS> dummy)  \
    {                                                                                 \
        return dummy.template operator()(v);                                          \
    }

#define CPIE_MPL_PIPES_DEF_CONST_PIPE_O1_WITH_TARGS(x, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1) \
    template <DEC_TEMPLATE_ARGS0, concepts::PieTensorLike T>                                                                   \
    constexpr auto operator|(const T &v, details::dummy_##x##T<TEMPLATE_ARGS0> dummy)                                          \
    {                                                                                                                          \
        return dummy.template operator()(v);                                                                                   \
    }                                                                                                                          \
    template <DEC_TEMPLATE_ARGS1, concepts::PieTensorLike T>                                                                   \
    constexpr auto operator|(const T &v, details::dummy_##x##O1T<TEMPLATE_ARGS1> dummy)                                        \
    {                                                                                                                          \
        return dummy.template operator()(v);                                                                                   \
    }

#define CPIE_MPL_PIPES_DEF_CONST_PIPE_O2_WITH_TARGS(x, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2) \
    template <DEC_TEMPLATE_ARGS0, concepts::PieTensorLike T>                                                                                                       \
    constexpr auto operator|(const T &v, details::dummy_##x##T<TEMPLATE_ARGS0> dummy)                                                                              \
    {                                                                                                                                                              \
        return dummy.template operator()(v);                                                                                                                       \
    }                                                                                                                                                              \
    template <DEC_TEMPLATE_ARGS1, concepts::PieTensorLike T>                                                                                                       \
    constexpr auto operator|(const T &v, details::dummy_##x##O1T<TEMPLATE_ARGS1> dummy)                                                                            \
    {                                                                                                                                                              \
        return dummy.template operator()(v);                                                                                                                       \
    }                                                                                                                                                              \
    template <DEC_TEMPLATE_ARGS2, concepts::PieTensorLike T>                                                                                                       \
    constexpr auto operator|(const T &v, details::dummy_##x##O2T<TEMPLATE_ARGS2> dummy)                                                                            \
    {                                                                                                                                                              \
        return dummy.template operator()(v);                                                                                                                       \
    }

#define CPIE_MPL_PIPES_DEF_CONST_PIPE_O3_WITH_TARGS(x, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2, DEC_TEMPLATE_ARGS3, TEMPLATE_ARGS3) \
    template <DEC_TEMPLATE_ARGS0, concepts::PieTensorLike T>                                                                                                                                           \
    constexpr auto operator|(const T &v, details::dummy_##x##T<TEMPLATE_ARGS0> dummy)                                                                                                                  \
    {                                                                                                                                                                                                  \
        return dummy.template operator()(v);                                                                                                                                                           \
    }                                                                                                                                                                                                  \
    template <DEC_TEMPLATE_ARGS1, concepts::PieTensorLike T>                                                                                                                                           \
    constexpr auto operator|(const T &v, details::dummy_##x##O1T<TEMPLATE_ARGS1> dummy)                                                                                                                \
    {                                                                                                                                                                                                  \
        return dummy.template operator()(v);                                                                                                                                                           \
    }                                                                                                                                                                                                  \
    template <DEC_TEMPLATE_ARGS2, concepts::PieTensorLike T>                                                                                                                                           \
    constexpr auto operator|(const T &v, details::dummy_##x##O2T<TEMPLATE_ARGS2> dummy)                                                                                                                \
    {                                                                                                                                                                                                  \
        return dummy.template operator()(v);                                                                                                                                                           \
    }                                                                                                                                                                                                  \
    template <DEC_TEMPLATE_ARGS3, concepts::PieTensorLike T>                                                                                                                                           \
    constexpr auto operator|(const T &v, details::dummy_##x##O3T<TEMPLATE_ARGS3> dummy)                                                                                                                \
    {                                                                                                                                                                                                  \
        return dummy.template operator()(v);                                                                                                                                                           \
    }

#define CPIE_MPL_PIPES_DEF_WITH_TARGS(name, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS)   \
    CPIE_MPL_PIPES_DEF_DUMMY_WITH_TARGS(name, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS) \
    CPIE_MPL_PIPES_DEF_FUNC_WITH_TARGS(name, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS)  \
    CPIE_MPL_PIPES_DEF_PIPE_WITH_TARGS(name, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS)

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

#define CPIE_MPL_PIPES_CONST_DEF_WITH_TARGS(name, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS)   \
    CPIE_MPL_PIPES_DEF_CONST_DUMMY_WITH_TARGS(name, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS) \
    CPIE_MPL_PIPES_DEF_FUNC_WITH_TARGS(name, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS)        \
    CPIE_MPL_PIPES_DEF_CONST_PIPE_WITH_TARGS(name, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS)

#define CPIE_MPL_PIPES_CONST_DEF_O1_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1)   \
    CPIE_MPL_PIPES_DEF_CONST_DUMMY_O1_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1) \
    CPIE_MPL_PIPES_DEF_FUNC_O1_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1)        \
    CPIE_MPL_PIPES_DEF_CONST_PIPE_O1_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1)

#define CPIE_MPL_PIPES_CONST_DEF_O2_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2)   \
    CPIE_MPL_PIPES_DEF_CONST_DUMMY_O2_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2) \
    CPIE_MPL_PIPES_DEF_FUNC_O2_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2)        \
    CPIE_MPL_PIPES_DEF_CONST_PIPE_O2_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2)

#define CPIE_MPL_PIPES_CONST_DEF_O3_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2, DEC_TEMPLATE_ARGS3, TEMPLATE_ARGS3)   \
    CPIE_MPL_PIPES_DEF_CONST_DUMMY_O3_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2, DEC_TEMPLATE_ARGS3, TEMPLATE_ARGS3) \
    CPIE_MPL_PIPES_DEF_FUNC_O3_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2, DEC_TEMPLATE_ARGS3, TEMPLATE_ARGS3)        \
    CPIE_MPL_PIPES_DEF_CONST_PIPE_O3_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2, DEC_TEMPLATE_ARGS3, TEMPLATE_ARGS3)

#define CPIE_MPL_PIPES_DEF_XV_WITH_TARGS(name, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS)                              \
    CPIE_MPL_PIPES_DEF_WITH_TARGS(v_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS), CPIE_MACRO_ARG(TEMPLATE_ARGS)) \
    CPIE_MPL_PIPES_CONST_DEF_WITH_TARGS(x_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS), CPIE_MACRO_ARG(TEMPLATE_ARGS))

#define CPIE_MPL_PIPES_DEF_XV_O1_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1)                                                              \
    CPIE_MPL_PIPES_DEF_O1_WITH_TARGS(v_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS0), CPIE_MACRO_ARG(TEMPLATE_ARGS0), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS1), CPIE_MACRO_ARG(TEMPLATE_ARGS1)) \
    CPIE_MPL_PIPES_CONST_DEF_O1_WITH_TARGS(x_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS0), CPIE_MACRO_ARG(TEMPLATE_ARGS0), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS1), CPIE_MACRO_ARG(TEMPLATE_ARGS1))

#define CPIE_MPL_PIPES_DEF_XV_O2_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2)                                                                                              \
    CPIE_MPL_PIPES_DEF_O2_WITH_TARGS(v_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS0), CPIE_MACRO_ARG(TEMPLATE_ARGS0), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS1), CPIE_MACRO_ARG(TEMPLATE_ARGS1), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS2), CPIE_MACRO_ARG(TEMPLATE_ARGS2)) \
    CPIE_MPL_PIPES_CONST_DEF_O2_WITH_TARGS(x_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS0), CPIE_MACRO_ARG(TEMPLATE_ARGS0), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS1), CPIE_MACRO_ARG(TEMPLATE_ARGS1), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS2), CPIE_MACRO_ARG(TEMPLATE_ARGS2))

#define CPIE_MPL_PIPES_DEF_XV_O3_WITH_TARGS(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2, DEC_TEMPLATE_ARGS3, TEMPLATE_ARGS3)                                                                                                                              \
    CPIE_MPL_PIPES_DEF_O3_WITH_TARGS(v_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS0), CPIE_MACRO_ARG(TEMPLATE_ARGS0), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS1), CPIE_MACRO_ARG(TEMPLATE_ARGS1), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS2), CPIE_MACRO_ARG(TEMPLATE_ARGS2), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS3), CPIE_MACRO_ARG(TEMPLATE_ARGS3)) \
    CPIE_MPL_PIPES_CONST_DEF_O3_WITH_TARGS(x_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS0), CPIE_MACRO_ARG(TEMPLATE_ARGS0), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS1), CPIE_MACRO_ARG(TEMPLATE_ARGS1), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS2), CPIE_MACRO_ARG(TEMPLATE_ARGS2), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS3), CPIE_MACRO_ARG(TEMPLATE_ARGS3))

#pragma endregion

#endif