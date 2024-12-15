#include <string>
#include "mpl/common_defines.hxx"

namespace cpie
{
    namespace traits
    {
        template <typename T>
        const std::string type_name<T>::name()
        {
            return "unknow type";
        }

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
        struct _type_name<long double>
        {
            inline constexpr static const char *value = "ld";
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
    }

    template <typename T>
    inline std::string get_type_name(T &&)
    {
        return traits::type_name<std::remove_reference_t<T>>::name();
    }

    // refer to https://zhuanlan.zhihu.com/p/435605194
    template <typename T>
    std::string type_to_string()
    {
#if defined(_MSC_VER)
        std::string type_name{__FUNCSIG__};
        // class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > __cdecl type_to_string<int&>(void)
        auto start_pos = type_name.find_first_of('<',
                                                 std::string(typeid(std::string).name()).size()) +
                         1;
        auto end_pos = type_name.find_last_of('>');
        return type_name.substr(start_pos, (end_pos - start_pos));
#elif defined(__clang__)
        std::string type_name{__PRETTY_FUNCTION__};
        auto start_pos = type_name.find_first_of('=') + 2;
        auto end_pos = type_name.find_first_of(']', start_pos);
        return type_name.substr(start_pos, (end_pos - start_pos));

#elif defined(__GNUC__)
        std::string type_name{__PRETTY_FUNCTION__};
        // std::__cxx11::string type_to_string() [with T = int&; std::__cxx11::string = std::__cxx11::basic_string<char>]
        auto start_pos = type_name.find_first_of('=') + 2;
        auto end_pos = type_name.find_first_of(';', start_pos);
        return type_name.substr(start_pos, (end_pos - start_pos));
#endif
    }
} /*end cpie*/