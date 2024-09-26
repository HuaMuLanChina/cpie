#define TRAITS_DEFINE(X)                      \
    template <>                               \
    struct is_const<X> : std::true_type       \
    {                                         \
    };                                        \
    template <>                               \
    struct is_view<X> : std::false_type       \
    {                                         \
    };                                        \
    template <>                               \
    struct is_const_view<X> : std::false_type \
    {                                         \
    };                                        \
    template <>                               \
    struct dimension<X>                       \
    {                                         \
        using type = shape_idx::shape<1>;     \
    };                                        \
    template <t_dimension... K>               \
    struct access<X, K...>                    \
    {                                         \
        static constexpr auto get(const X &p) \
        {                                     \
            return p;                         \
        }                                     \
    };                                        \
    template <>                               \
    struct tag<X>                             \
    {                                         \
        using type = tensor_tag;              \
    };                                        \
    template <>                               \
    struct data_type<X>                       \
    {                                         \
        using type = X;                       \
    };                                        \
    template <>                               \
    struct coords_type<X>                     \
    {                                         \
        using type = X;                       \
    };                                        \
    template <>                               \
    struct repr<X>                            \
    {                                         \
        static std::string str(const X &v)    \
        {                                     \
            return std::to_string(v);         \
        }                                     \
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
            // template <>
            // struct view<float> : std::false_type{};

            // template <>
            // struct const_view<float> : std::false_type{};

            // template <>
            // struct dimension<float>
            // {
            //     using type = shape_idx::shape<1>;
            // };

            // template <t_dimension... K>
            // struct access<float, K...>
            // {
            //     static constexpr auto get(const float &p)
            //     {
            //         return p;
            //     }
            // };

            // template <>
            // struct tag<float>
            // {
            //     using type = tensor_tag;
            // };

            // template <>
            // struct data_type<float>
            // {
            //     using type = float;
            // };

            // template <>
            // struct coords_type<float>
            // {
            //     using type = float;
            // };

            // template <>
            // struct repr<float>
            // {
            //     constexpr static std::string str(const float &v)
            //     {
            //         return std::to_string(v);
            //     }
            // };
        } // namespace traits

    } // namespace mpl
} // namespace cpie
#undef TRAITS_DEFINE