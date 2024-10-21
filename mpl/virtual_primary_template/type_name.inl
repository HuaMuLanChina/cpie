#include <string>
#include "../mpl_common_defines.hpp"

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
            struct _type_name<long long>
            {
                inline constexpr static const char *value = "ll";
            };

            template <>
            struct _type_name<unsigned long>
            {
                inline constexpr static const char *value = "L";
            };

            template <>
            struct _type_name<unsigned long long>
            {
                inline constexpr static const char *value = "LL";
            };


            // template <typename T>
            // std::string type_name<T> :: name()
            // {
            //     return _type_name<T>::value;
            // };

            // template <typename T>
            // struct type_name<const T>
            // {
            //     static std::string name()
            //     {
            //         return "const" + type_name<T>::name();
            //     }
            // };

            // template <typename T>
            // struct type_name<T&>
            // {
            //     static std::string name()
            //     {
            //         return type_name<T>::name() + "&";
            //     }
            // };
        }

        template <typename T>
        inline std::string get_type_name(T&&) 
        {
            return traits::type_name<std::remove_cvref_t<T>>::name();
        }
    } /*end mpl*/
} /*end cpie*/