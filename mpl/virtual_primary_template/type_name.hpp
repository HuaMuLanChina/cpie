#ifndef PIE_GEOMETRY_MPL_TYPE_NAME_HPP
#define PIE_GEOMETRY_MPL_TYPE_NAME_HPP

#include <string>
#include "mpl_common_defines.hpp"

using namespace std::literals::string_view_literals;
namespace cpie
{
    namespace mpl
    {
        namespace traits
        {
            template <typename T>
            struct _type_name
            {
                inline constexpr static const char *value = "*";
            };

            template <>
            struct _type_name<bool>
            {
                inline constexpr static const char *value = "b";
            };

            template <>
            struct _type_name<float>
            {
                inline constexpr static const char *value = "f";
            };

            template <>
            struct _type_name<double>
            {
                inline constexpr static const char *value = "d";
            };

            template <>
            struct _type_name<char>
            {
                inline constexpr static const char *value = "c";
            };

            template <>
            struct _type_name<unsigned char>
            {
                inline constexpr static const char *value = "C";
            };

            template <>
            struct _type_name<int>
            {
                inline constexpr static const char *value = "i";
            };

            template <>
            struct _type_name<unsigned int>
            {
                inline constexpr static const char *value = "I";
            };

            template <>
            struct _type_name<short>
            {
                inline constexpr static const char *value = "s";
            };

            template <>
            struct _type_name<unsigned short>
            {
                inline constexpr static const char *value = "S";
            };

            template <>
            struct _type_name<long>
            {
                inline constexpr static const char *value = "l";
            };

            template <>
            struct _type_name<unsigned long>
            {
                inline constexpr static const char *value = "L";
            };

            template <typename T>
            struct type_name : _type_name<T>
            {
                inline constexpr static const std::string name()
                {
                    return _type_name<T>::value;
                }
            };
        }

        template <typename T>
        inline constexpr const std::string type_name = traits::type_name<std::remove_cvref_t<T>>::name(); // constexpr 编译期可确定表达式 与 object的“常性”不是一回事

        template <typename T>
        inline constexpr const std::string get_type_name(T&&) 
        {
            return traits::type_name<std::remove_cvref_t<T>>::name();
        }

        template <typename T>
        inline constexpr char *type_name_full = typeid(T).name();
    } /*end mpl*/
} /*end cpie*/

#endif