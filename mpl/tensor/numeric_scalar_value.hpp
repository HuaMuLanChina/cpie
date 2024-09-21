#ifndef CPIE_MLP_TENSOR_NUMERIC_SCALAR_VALUE_HPP
#define CPIE_MLP_TENSOR_NUMERIC_SCALAR_VALUE_HPP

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

namespace cpie
{
    namespace mpl
    {
        namespace traits
        {
            // float
            template <>
            struct dimension<float>;

            template <t_dimension... K>
            struct access<float, K...>;

            template <>
            struct tag<float>;

            template <>
            struct data_type<float>;

            template <>
            struct coords_type<float>;

            template <>
            struct repr<float>;

            // double
            template <>
            struct dimension<double>;

            template <t_dimension... K>
            struct access<double, K...>;

            template <>
            struct tag<double>;

            template <>
            struct data_type<double>;

            template <>
            struct coords_type<double>;

            template <>
            struct repr<double>;

            // bool
            template <>
            struct dimension<bool>;

            template <t_dimension... K>
            struct access<bool, K...>;

            template <>
            struct tag<bool>;

            template <>
            struct data_type<bool>;

            template <>
            struct coords_type<bool>;

            template <>
            struct repr<bool>;

            // char
            template <>
            struct dimension<char>;

            template <t_dimension... K>
            struct access<char, K...>;

            template <>
            struct tag<char>;

            template <>
            struct data_type<char>;

            template <>
            struct coords_type<char>;

            template <>
            struct repr<char>;

            // unsigned char
            template <>
            struct dimension<unsigned char>;

            template <t_dimension... K>
            struct access<unsigned char, K...>;

            template <>
            struct tag<unsigned char>;

            template <>
            struct data_type<unsigned char>;

            template <>
            struct coords_type<unsigned char>;

            template <>
            struct repr<unsigned char>;

            // int
            template <>
            struct dimension<int>;

            template <t_dimension... K>
            struct access<int, K...>;

            template <>
            struct tag<int>;

            template <>
            struct data_type<int>;

            template <>
            struct coords_type<int>;

            template <>
            struct repr<int>;

            // unsigned int
            template <>
            struct dimension<unsigned int>;

            template <t_dimension... K>
            struct access<unsigned int, K...>;

            template <>
            struct tag<unsigned int>;

            template <>
            struct data_type<unsigned int>;

            template <>
            struct coords_type<unsigned int>;

            template <>
            struct repr<unsigned int>;

            // short
            template <>
            struct dimension<short>;

            template <t_dimension... K>
            struct access<short, K...>;

            template <>
            struct tag<short>;

            template <>
            struct data_type<short>;

            template <>
            struct coords_type<short>;

            template <>
            struct repr<short>;

            // unsigned short
            template <>
            struct dimension<unsigned short>;

            template <t_dimension... K>
            struct access<unsigned short, K...>;

            template <>
            struct tag<unsigned short>;

            template <>
            struct data_type<unsigned short>;

            template <>
            struct coords_type<unsigned short>;

            template <>
            struct repr<unsigned short>;

            // long
            template <>
            struct dimension<long>;

            template <t_dimension... K>
            struct access<long, K...>;

            template <>
            struct tag<long>;

            template <>
            struct data_type<long>;

            template <>
            struct coords_type<long>;

            template <>
            struct repr<long>;

            // long long
            template <>
            struct dimension<long long>;

            template <t_dimension... K>
            struct access<long long, K...>;

            template <>
            struct tag<long long>;

            template <>
            struct data_type<long long>;

            template <>
            struct coords_type<long long>;

            template <>
            struct repr<long long>;

            // unsigned long
            template <>
            struct dimension<unsigned long>;

            template <t_dimension... K>
            struct access<unsigned long, K...>;

            template <>
            struct tag<unsigned long>;

            template <>
            struct data_type<unsigned long>;

            template <>
            struct coords_type<unsigned long>;

            template <>
            struct repr<unsigned long>;

            // unsigned long long
            template <>
            struct dimension<unsigned long long>;

            template <t_dimension... K>
            struct access<unsigned long long, K...>;

            template <>
            struct tag<unsigned long long>;

            template <>
            struct data_type<unsigned long long>;

            template <>
            struct coords_type<unsigned long long>;

            template <>
            struct repr<unsigned long long>;
        } // namespace traits
    } // namespace mpl
} // namespace cpie

#endif // MSVC_ONLY

#include "numeric_scalar_value.inl"

#endif // CPIE_MLP_TENSOR_NUMERIC_SCALAR_VALUE_HPP