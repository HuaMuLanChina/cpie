#ifndef CPIE_MLP_TENSOR_STDARRAY_HXX
#define CPIE_MLP_TENSOR_STDARRAY_HXX

#include <array>
#define TRAITS_DECLARE0(X)               \
    template <typename T, std::size_t N> \
    struct X<std::array<T, N>>;

#define TRAITS_DECLARE1(X)               \
    template <typename T, std::size_t N> \
    struct X<const std::array<T, N>>;

#define TRAITS_DECLARE(X) \
    TRAITS_DECLARE0(X)    \
    TRAITS_DECLARE1(X)

namespace cpie::mpl
{
    namespace traits
    {
        TRAITS_DECLARE(is_tensor_like)
        TRAITS_DECLARE(is_const)
        TRAITS_DECLARE(is_bijective)
        TRAITS_DECLARE(is_contiguous)
        TRAITS_DECLARE(is_view)
        TRAITS_DECLARE(dimension)
        TRAITS_DECLARE(value_type)
        TRAITS_DECLARE(type_name)
        TRAITS_DECLARE(repr)

        template <typename T, std::size_t N, t_dimension... K>
        struct access<std::array<T, N>, K...>;

        template <typename T, std::size_t N, t_dimension K>
            requires(N > K)
        struct access<std::array<T, N>, K>;

        template <typename T, std::size_t N, t_dimension... K>
        struct access<const std::array<T, N>, K...>;

        template <typename T, std::size_t N, t_dimension K>
            requires(N > K)
        struct access<const std::array<T, N>, K>;

    } // namespace traits

} // namespace cpie::mpl

#undef TRAITS_DECLARE0
#undef TRAITS_DECLARE1
#undef TRAITS_DECLARE

#endif
