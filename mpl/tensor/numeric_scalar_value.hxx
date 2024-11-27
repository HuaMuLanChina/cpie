#ifndef CPIE_MLP_TENSOR_NUMERIC_SCALAR_VALUE_HXX
#define CPIE_MLP_TENSOR_NUMERIC_SCALAR_VALUE_HXX
#include "TENSOR_DECLARE.HXX"

// #define TRAITS_DECLARE(X)       \
//     template <>                 \
//     struct is_tensor_like<X>;   \
//     template <>                 \
//     struct is_const<X>;         \
//     template <>                 \
//     struct is_contiguous<X>;    \
//     template <>                 \
//     struct is_view<X>;          \
//     template <>                 \
//     struct dimension<X>;        \
//     template <t_dimension... K> \
//     struct access<X, K...>;     \
//     template <>                 \
//     struct value_type<X>;       \
//     template <>                 \
//     struct repr<X>;

namespace cpie
{
    namespace mpl
    {
        namespace traits
        {
            // CPIE_EXP_TRAITS_DECLARE_KS_ONLY_T0(bool)

            CPIE_EXP_TRAITS_DECLARE_KS_ONLY_T0(bool)
            CPIE_EXP_TRAITS_DECLARE_KS_ONLY_T0(float)
            CPIE_EXP_TRAITS_DECLARE_KS_ONLY_T0(double)
            CPIE_EXP_TRAITS_DECLARE_KS_ONLY_T0(long double)
            CPIE_EXP_TRAITS_DECLARE_KS_ONLY_T0(char)
            CPIE_EXP_TRAITS_DECLARE_KS_ONLY_T0(unsigned char)
            CPIE_EXP_TRAITS_DECLARE_KS_ONLY_T0(int)
            CPIE_EXP_TRAITS_DECLARE_KS_ONLY_T0(unsigned int)
            CPIE_EXP_TRAITS_DECLARE_KS_ONLY_T0(short)
            CPIE_EXP_TRAITS_DECLARE_KS_ONLY_T0(unsigned short)
            CPIE_EXP_TRAITS_DECLARE_KS_ONLY_T0(long)
            CPIE_EXP_TRAITS_DECLARE_KS_ONLY_T0(unsigned long)
            CPIE_EXP_TRAITS_DECLARE_KS_ONLY_T0(long long)
            CPIE_EXP_TRAITS_DECLARE_KS_ONLY_T0(unsigned long long)
        } // namespace traits
    } // namespace mpl
} // namespace cpie

// #undef TRAITS_DECLARE

#endif // CPIE_MLP_TENSOR_NUMERIC_SCALAR_VALUE_HXX