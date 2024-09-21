#ifndef CPIE_MLP_TENSOR_NUMERIC_SCALAR_VALUE_HXX
#define CPIE_MLP_TENSOR_NUMERIC_SCALAR_VALUE_HXX

#ifdef MSVC_ONLY

#include "mpl/concept.hpp"
#include "mpl/shape.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace traits
        {
            template <concepts::Arithmetic _T>
            struct dimension<_T>;

            template <concepts::Arithmetic _T, t_dimension... K>
            struct access<_T, K...>;

            template <concepts::Arithmetic _T>
            struct tag<_T>;

            template <concepts::Arithmetic _T>
            struct data_type<_T>;

            template <concepts::Arithmetic _T>
            struct coords_type<_T>;

            template <concepts::Arithmetic _T>
            struct repr<_T>;
        } // namespace traits

    } // namespace mpl
} // namespace cpie

#else

#define TRAITS_DECLARE(X)       \
    template <>                 \
    struct view<X>;             \
    template <>                 \
    struct const_view<X>;       \
    template <>                 \
    struct dimension<X>;        \
    template <t_dimension... K> \
    struct access<X, K...>;     \
    template <>                 \
    struct tag<X>;              \
    template <>                 \
    struct data_type<X>;        \
    template <>                 \
    struct coords_type<X>;      \
    template <>                 \
    struct repr<X>;

namespace cpie
{
    namespace mpl
    {
        namespace traits
        {
            TRAITS_DECLARE(bool)
            TRAITS_DECLARE(float)
            TRAITS_DECLARE(double)
            TRAITS_DECLARE(char)
            TRAITS_DECLARE(unsigned char)
            TRAITS_DECLARE(int)
            TRAITS_DECLARE(unsigned int)
            TRAITS_DECLARE(short)
            TRAITS_DECLARE(unsigned short)
            TRAITS_DECLARE(long)
            TRAITS_DECLARE(unsigned long)
            TRAITS_DECLARE(long long)
            TRAITS_DECLARE(unsigned long long)
            // // float
            // template <>
            // struct view<float>;

            // template <>
            // struct const_view<float>;

            // template <>
            // struct dimension<float>;

            // template <t_dimension... K>
            // struct access<float, K...>;

            // template <>
            // struct tag<float>;

            // template <>
            // struct data_type<float>;

            // template <>
            // struct coords_type<float>;

            // template <>
            // struct repr<float>;
        } // namespace traits
    } // namespace mpl
} // namespace cpie
#undef TRAITS_DECLARE

#endif // MSVC_ONLY

#endif // CPIE_MLP_TENSOR_NUMERIC_SCALAR_VALUE_HXX