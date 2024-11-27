#define TRAITS_DEFINE(X)                                        \
    template <>                                                 \
    struct is_tensor_like<X> : std::true_type                   \
    {                                                           \
    };                                                          \
    template <>                                                 \
    struct is_tensor_like<const X> : std::true_type             \
    {                                                           \
    };                                                          \
    template <>                                                 \
    struct is_const<X> : std::true_type                         \
    {                                                           \
    };                                                          \
    template <>                                                 \
    struct is_const<const X> : std::true_type                   \
    {                                                           \
    };                                                          \
    template <>                                                 \
    struct is_bijective<X> : std::true_type                     \
    {                                                           \
    };                                                          \
    template <>                                                 \
    struct is_bijective<const X> : std::true_type               \
    {                                                           \
    };                                                          \
    template <>                                                 \
    struct is_contiguous<X> : std::false_type                   \
    {                                                           \
    };                                                          \
    template <>                                                 \
    struct is_contiguous<const X> : std::false_type             \
    {                                                           \
    };                                                          \
    template <>                                                 \
    struct is_view<X> : std::false_type                         \
    {                                                           \
    };                                                          \
    template <>                                                 \
    struct is_view<const X> : std::false_type                   \
    {                                                           \
    };                                                          \
    template <>                                                 \
    struct dimension<X>                                         \
    {                                                           \
        using type = shape_idx::shape<1>;                       \
    };                                                          \
    template <t_dimension... K>                                 \
    struct access<X, K...>                                      \
    {                                                           \
        static constexpr auto get(const X &p)                   \
        {                                                       \
            return p;                                           \
        }                                                       \
    };                                                          \
    template <t_dimension... K>                                 \
    struct access<const X, K...>                                \
    {                                                           \
        static constexpr auto get(const X &p)                   \
        {                                                       \
            return p;                                           \
        }                                                       \
    };                                                          \
    template <>                                                 \
    struct value_type<X>                                        \
    {                                                           \
        using type = X;                                         \
    };                                                          \
    template <>                                                 \
    struct value_type<const X>                                  \
    {                                                           \
        using type = X;                                         \
    };                                                          \
    template <>                                                 \
    struct repr<X>                                              \
    {                                                           \
        static std::string str(const X &v)                      \
        {                                                       \
            return std::format("{}", v);                        \
        }                                                       \
    };                                                          \
    template <>                                                 \
    struct repr<const X>                                        \
    {                                                           \
        static std::string str(const X &v)                      \
        {                                                       \
            return std::format("{}", v);                        \
        }                                                       \
    };                                                          \
    template <>                                                 \
    struct type_name<X>                                         \
    {                                                           \
        static std::string name()                               \
        {                                                       \
            return _type_name<X>::value;                        \
        };                                                      \
    };                                                          \
    template <>                                                 \
    struct type_name<const X>                                   \
    {                                                           \
        static std::string name()                               \
        {                                                       \
            return "const" + std::string(_type_name<X>::value); \
        };                                                      \
    };

namespace cpie
{
    namespace mpl
    {
        namespace traits
        {
            // float
            TRAITS_DEFINE(bool)
            TRAITS_DEFINE(float)
            TRAITS_DEFINE(double)
            TRAITS_DEFINE(long double)
            TRAITS_DEFINE(char)
            TRAITS_DEFINE(unsigned char)
            TRAITS_DEFINE(int)
            TRAITS_DEFINE(unsigned int)
            TRAITS_DEFINE(short)
            TRAITS_DEFINE(unsigned short)
            TRAITS_DEFINE(long)
            TRAITS_DEFINE(unsigned long)
            TRAITS_DEFINE(long long)
            TRAITS_DEFINE(unsigned long long)

        } // namespace traits

    } // namespace mpl
} // namespace cpie
#undef TRAITS_DEFINE