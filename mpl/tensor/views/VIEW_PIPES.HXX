#ifndef CPIE_MPL_TENSOR_VIEWS_VIEW_PIPES_HXX
#define CPIE_MPL_TENSOR_VIEWS_VIEW_PIPES_HXX

#define CPIE_VIEWS_PIPES_DEC_DUMMY(x) \
    namespace details                 \
    {                                 \
        struct dummy_##x##T;          \
    } // namespace details

#define CPIE_VIEWS_PIPES_DEC_FUNC(x) \
    constexpr auto x();

#define CPIE_VIEWS_PIPES_DEC_PIPE(x, DEC_TEMPLATE_ARGS) \
    template <DEC_TEMPLATE_ARGS>                        \
    constexpr auto operator|(const T &, details::dummy_##x##T dummy);

#define CPIE_VIEWS_PIPES_DEC(name, DEC_TEMPLATE_ARGS) \
    CPIE_VIEWS_PIPES_DEC_DUMMY(name)                  \
    CPIE_VIEWS_PIPES_DEC_FUNC(name)                   \
    CPIE_VIEWS_PIPES_DEC_PIPE(name, DEC_TEMPLATE_ARGS)

#define CPIE_VIEWS_PIPES_DEC_O1(name, DEC_TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1) \
    CPIE_VIEWS_PIPES_DEC_DUMMY(name)                                          \
    CPIE_VIEWS_PIPES_DEC_FUNC(name)                                           \
    CPIE_VIEWS_PIPES_DEC_PIPE(name, DEC_TEMPLATE_ARGS0)                       \
    CPIE_VIEWS_PIPES_DEC_PIPE(name, DEC_TEMPLATE_ARGS1)

#define CPIE_VIEWS_PIPES_DEC_O2(name, DEC_TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2) \
    CPIE_VIEWS_PIPES_DEC_DUMMY(name)                                                              \
    CPIE_VIEWS_PIPES_DEC_FUNC(name)                                                               \
    CPIE_VIEWS_PIPES_DEC_PIPE(name, DEC_TEMPLATE_ARGS0)                                           \
    CPIE_VIEWS_PIPES_DEC_PIPE(name, DEC_TEMPLATE_ARGS1)                                           \
    CPIE_VIEWS_PIPES_DEC_PIPE(name, DEC_TEMPLATE_ARGS2)

#define CPIE_VIEWS_PIPES_DEC_XV(name, DEC_TEMPLATE_ARGS)              \
    CPIE_VIEWS_PIPES_DEC(v_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS)) \
    CPIE_VIEWS_PIPES_DEC(x_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS))

#define CPIE_VIEWS_PIPES_DEC_XV_O1(name, DEC_TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1)                              \
    CPIE_VIEWS_PIPES_DEC_O1(v_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS0), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS1)) \
    CPIE_VIEWS_PIPES_DEC_O1(x_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS0), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS1))

#define CPIE_VIEWS_PIPES_DEC_XV_O2(name, DEC_TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2)                                              \
    CPIE_VIEWS_PIPES_DEC_O2(v_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS0), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS1), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS2)) \
    CPIE_VIEWS_PIPES_DEC_O2(x_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS0), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS1), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS2))

#define CPIE_VIEWS_PIPES_DEF_DUMMY(x, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS) \
    namespace details                                                   \
    {                                                                   \
        struct dummy_##x##T                                             \
        {                                                               \
            template <DEC_TEMPLATE_ARGS>                                \
            _NODISCARD constexpr auto operator()(const T &v) const      \
            {                                                           \
                return cpie::mpl::x<TEMPLATE_ARGS>(v);                  \
            }                                                           \
        };                                                              \
    }

#define CPIE_VIEWS_PIPES_DEF_DUMMY_O1(x, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1) \
    namespace details                                                                                            \
    {                                                                                                            \
        struct dummy_##x##T                                                                                      \
        {                                                                                                        \
            template <DEC_TEMPLATE_ARGS0>                                                                        \
            _NODISCARD constexpr auto operator()(const T &v) const                                               \
            {                                                                                                    \
                return cpie::mpl::x<TEMPLATE_ARGS0>(v);                                                          \
            }                                                                                                    \
            template <DEC_TEMPLATE_ARGS1>                                                                        \
            _NODISCARD constexpr auto operator()(const T &v) const                                               \
            {                                                                                                    \
                return cpie::mpl::x<TEMPLATE_ARGS1>(v);                                                          \
            }                                                                                                    \
        };                                                                                                       \
    }

#define CPIE_VIEWS_PIPES_DEF_DUMMY_O2(x, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2) \
    namespace details                                                                                                                                \
    {                                                                                                                                                \
        struct dummy_##x##T                                                                                                                          \
        {                                                                                                                                            \
            template <DEC_TEMPLATE_ARGS0>                                                                                                            \
            _NODISCARD constexpr auto operator()(const T &v) const                                                                                   \
            {                                                                                                                                        \
                return cpie::mpl::x<TEMPLATE_ARGS0>(v);                                                                                              \
            }                                                                                                                                        \
            template <DEC_TEMPLATE_ARGS1>                                                                                                            \
            _NODISCARD constexpr auto operator()(const T &v) const                                                                                   \
            {                                                                                                                                        \
                return cpie::mpl::x<TEMPLATE_ARGS1>(v);                                                                                              \
            }                                                                                                                                        \
            template <DEC_TEMPLATE_ARGS2>                                                                                                            \
            _NODISCARD constexpr auto operator()(const T &v) const                                                                                   \
            {                                                                                                                                        \
                return cpie::mpl::x<TEMPLATE_ARGS2>(v);                                                                                              \
            }                                                                                                                                        \
        };                                                                                                                                           \
    }

#define CPIE_VIEWS_PIPES_DEF_FUNC(x)    \
    constexpr auto x()                  \
    {                                   \
        return details::dummy_##x##T{}; \
    }

#define CPIE_VIEWS_PIPES_DEF_PIPE(x, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS) \
    template <DEC_TEMPLATE_ARGS>                                       \
    constexpr auto operator|(const T &v, details::dummy_##x##T dummy)  \
    {                                                                  \
        return dummy.template operator()<TEMPLATE_ARGS>(v);            \
    }

#define CPIE_VIEWS_PIPES_DEF(name, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS)   \
    CPIE_VIEWS_PIPES_DEF_DUMMY(name, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS) \
    CPIE_VIEWS_PIPES_DEF_FUNC(name)                                    \
    CPIE_VIEWS_PIPES_DEF_PIPE(name, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS)

#define CPIE_VIEWS_PIPES_DEF_O1(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1)   \
    CPIE_VIEWS_PIPES_DEF_DUMMY_O1(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1) \
    CPIE_VIEWS_PIPES_DEF_FUNC(name)                                                                             \
    CPIE_VIEWS_PIPES_DEF_PIPE(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0)                                         \
    CPIE_VIEWS_PIPES_DEF_PIPE(name, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1)

#define CPIE_VIEWS_PIPES_DEF_O2(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2)   \
    CPIE_VIEWS_PIPES_DEF_DUMMY_O2(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2) \
    CPIE_VIEWS_PIPES_DEF_FUNC(name)                                                                                                                 \
    CPIE_VIEWS_PIPES_DEF_PIPE(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0)                                                                             \
    CPIE_VIEWS_PIPES_DEF_PIPE(name, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1)                                                                             \
    CPIE_VIEWS_PIPES_DEF_PIPE(name, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2)

#define CPIE_VIEWS_PIPES_DEF_XV(name, DEC_TEMPLATE_ARGS, TEMPLATE_ARGS)                              \
    CPIE_VIEWS_PIPES_DEF(v_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS), CPIE_MACRO_ARG(TEMPLATE_ARGS)) \
    CPIE_VIEWS_PIPES_DEF(x_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS), CPIE_MACRO_ARG(TEMPLATE_ARGS))

#define CPIE_VIEWS_PIPES_DEF_XV_O1(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1)                                                              \
    CPIE_VIEWS_PIPES_DEF_O1(v_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS0), CPIE_MACRO_ARG(TEMPLATE_ARGS0), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS1), CPIE_MACRO_ARG(TEMPLATE_ARGS1)) \
    CPIE_VIEWS_PIPES_DEF_O1(x_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS0), CPIE_MACRO_ARG(TEMPLATE_ARGS0), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS1), CPIE_MACRO_ARG(TEMPLATE_ARGS1))

#define CPIE_VIEWS_PIPES_DEF_XV_O2(name, DEC_TEMPLATE_ARGS0, TEMPLATE_ARGS0, DEC_TEMPLATE_ARGS1, TEMPLATE_ARGS1, DEC_TEMPLATE_ARGS2, TEMPLATE_ARGS2)                                                                                              \
    CPIE_VIEWS_PIPES_DEF_O2(v_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS0), CPIE_MACRO_ARG(TEMPLATE_ARGS0), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS1), CPIE_MACRO_ARG(TEMPLATE_ARGS1), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS2), CPIE_MACRO_ARG(TEMPLATE_ARGS2)) \
    CPIE_VIEWS_PIPES_DEF_O2(x_##name, CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS0), CPIE_MACRO_ARG(TEMPLATE_ARGS0), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS1), CPIE_MACRO_ARG(TEMPLATE_ARGS1), CPIE_MACRO_ARG(DEC_TEMPLATE_ARGS2), CPIE_MACRO_ARG(TEMPLATE_ARGS2))

#endif