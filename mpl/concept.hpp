#ifndef PIE_GEOMETRY_MPL_CONCEPT_HPP
#define PIE_GEOMETRY_MPL_CONCEPT_HPP

#include <type_traits>
#include <cstddef>

namespace cpie
{
    namespace mpl
    {
        namespace concepts
        {
            // template <typename T>
            // concept Numeric = std::is_floating_point_v<T>
            // || std::is_same_v<long long, T>
            // || std::is_same_v<long, T>
            // || std::is_same_v<int, T>
            // || std::is_same_v<short, T>
            // || std::is_same_v<unsigned long long, T>
            // || std::is_same_v<unsigned long, T>
            // || std::is_same_v<unsigned int, T>
            // || std::is_same_v<unsigned short, T>;

            template<typename T>
            concept Floating = std::is_floating_point_v<T>;

            template<typename T>
            concept Arr = std::is_bounded_array_v<T>;

            template <typename T>
            concept Arithmetic = std::is_arithmetic_v<T>;

            template <typename T>
            concept Integral = std::is_integral_v<T>;

            template <typename T>
            concept Enum = std::is_enum_v<T>;

            template <typename T>
            concept Pointer = std::is_pointer_v<T>;

            template <typename T>
            concept MemberPointer = std::is_member_pointer_v<T>;

            template <typename T>
            concept Lvalue_Refer = std::is_lvalue_reference_v<T>;

            template <typename T>
            concept Nontype = (Integral<T> &&
                               Enum<T> &&
                               Pointer<T> &&
                               MemberPointer<T> &&
                               Lvalue_Refer<T> &&
                               std::is_null_pointer_v<T>);
        } // namespace concepts
    } // namespace mpl
} // namespace cpie

#endif