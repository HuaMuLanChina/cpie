#ifndef CPIE_MPL_TENSOR_VIEWS_VIEW_PIPES_HXX
#define CPIE_MPL_TENSOR_VIEWS_VIEW_PIPES_HXX

#pragma region no template args

#define CPIE_VIEWS_PIPES_DEC_DUMMY(x) \
    namespace details                 \
    {                                 \
        struct dummy_##x##T;          \
    } // namespace details

#define CPIE_VIEWS_PIPES_DEC_FUNC(x) \
    constexpr auto x();

#define CPIE_VIEWS_PIPES_DEC_PIPE(x)     \
    template <concepts::PieTensorLike T> \
    constexpr auto operator|(const T &, details::dummy_##x##T dummy);

#define CPIE_VIEWS_PIPES_DEC(name)   \
    CPIE_VIEWS_PIPES_DEC_DUMMY(name) \
    CPIE_VIEWS_PIPES_DEC_FUNC(name)  \
    CPIE_VIEWS_PIPES_DEC_PIPE(name)

#define CPIE_VIEWS_PIPES_DEC_XV(name) \
    CPIE_VIEWS_PIPES_DEC(v_##name)    \
    CPIE_VIEWS_PIPES_DEC(x_##name)

#define CPIE_VIEWS_PIPES_DEF_DUMMY(x)                  \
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

#define CPIE_VIEWS_PIPES_DEF_CONST_DUMMY(x)                        \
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

#define CPIE_VIEWS_PIPES_DEF_FUNC(x)    \
    constexpr auto x()                  \
    {                                   \
        return details::dummy_##x##T{}; \
    }

#define CPIE_VIEWS_PIPES_DEF_PIPE(x)                            \
    template <concepts::PieTensorLike T>                        \
    constexpr auto operator|(T &v, details::dummy_##x##T dummy) \
    {                                                           \
        return dummy.template operator()(v);                    \
    }

#define CPIE_VIEWS_PIPES_DEF_CONST_PIPE(x)                            \
    template <concepts::PieTensorLike T>                              \
    constexpr auto operator|(const T &v, details::dummy_##x##T dummy) \
    {                                                                 \
        return dummy.template operator()(v);                          \
    }

#define CPIE_VIEWS_PIPES_DEF(name)   \
    CPIE_VIEWS_PIPES_DEF_DUMMY(name) \
    CPIE_VIEWS_PIPES_DEF_FUNC(name)  \
    CPIE_VIEWS_PIPES_DEF_PIPE(name)

#define CPIE_VIEWS_PIPES_CONST_DEF(name)   \
    CPIE_VIEWS_PIPES_DEF_CONST_DUMMY(name) \
    CPIE_VIEWS_PIPES_DEF_FUNC(name)        \
    CPIE_VIEWS_PIPES_DEF_CONST_PIPE(name)

#define CPIE_VIEWS_PIPES_DEF_XV(name) \
    CPIE_VIEWS_PIPES_DEF(v_##name)    \
    CPIE_VIEWS_PIPES_CONST_DEF(x_##name)

#pragma endregion

#pragma region with template args
#pragma endregion

#endif