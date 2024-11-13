namespace cpie::mpl
{
    namespace traits
    {
        template <typename T, std::size_t N>
        struct is_tensor_like<std::array<T, N>> : std::true_type
        {
        };

        template <typename T, std::size_t N>
        struct is_tensor_like<const std::array<T, N>> : std::true_type
        {
        };

        template <typename T, std::size_t N>
        struct is_const<std::array<T, N>> : std::false_type
        {
        };

        template <typename T, std::size_t N>
        struct is_const<const std::array<T, N>> : std::true_type
        {
        };

        template <typename T, std::size_t N>
        struct is_bijective<std::array<T, N>> : std::true_type
        {
        };

        template <typename T, std::size_t N>
        struct is_bijective<const std::array<T, N>> : std::true_type
        {
        };

        template <typename T, std::size_t N>
        struct is_contiguous<std::array<T, N>> : std::true_type
        {
        };

        template <typename T, std::size_t N>
        struct is_contiguous<const std::array<T, N>> : std::true_type
        {
        };

        template <typename T, std::size_t N>
        struct is_view<std::array<T, N>> : std::false_type
        {
        };

        template <typename T, std::size_t N>
        struct is_view<const std::array<T, N>> : std::false_type
        {
        };

        template <typename T, std::size_t N>
        struct dimension<std::array<T, N>>
        {
            using type = shape_idx::shape<N>;
        };

        template <typename T, std::size_t N>
        struct dimension<const std::array<T, N>>
        {
            using type = typename dimension<std::array<T, N>>::type;
        };

        template <typename T, std::size_t N, t_dimension K>
            requires(N > K)
        struct access<std::array<T, N>, K>
        {
            using _T = std::array<T, N>;
            using value_type = typename value_type<_T>::type;

            static constexpr _T::const_reference get(const _T &p)
            {
                return p[K];
            }

            static void set(_T &p, const value_type &v)
            {
                p[K] = v;
            }
        };

        template <typename T, std::size_t N, t_dimension K>
            requires(N > K)
        struct access<const std::array<T, N>, K>
        {
            using _T = const std::array<T, N>;

            static constexpr _T::const_reference get(const _T &p)
            {
                return p[K];
            }
        };

        template <typename T, std::size_t N>
        struct value_type<std::array<T, N>>
        {
            using type = T;
        };

        template <typename T, std::size_t N>
        struct value_type<const std::array<T, N>>
        {
            using type = T;
        };

        template <typename T, std::size_t N>
        struct type_name<std::array<T, N>>
        {
            inline constexpr static const std::string name()
            {
                return "std::array" + type_name<dimension_t<std::array<T, N>>>::name() + type_name<typename value_type<std::array<T, N>>::type>::name();
            }
        };

        template <typename T, std::size_t N>
        struct type_name<const std::array<T, N>>
        {
            inline constexpr static const std::string name()
            {
                return "const " + type_name<std::array<T, N>>::name();
            }
        };

        template <typename T, std::size_t N>
        struct repr<std::array<T, N>>
        {
            using _T = std::array<T, N>;
            constexpr static std::string str(const _T &v)
            {
                return utls::shape_format(v);
            }
        };

        template <typename T, std::size_t N>
        struct repr<const std::array<T, N>>
        {
            using _T = const std::array<T, N>;
            constexpr static std::string str(const _T &v)
            {
                return utls::shape_format(v);
            }
        };

    } // namespace traits

} // namespace cpie::mpl