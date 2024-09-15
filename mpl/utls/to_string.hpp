/**
 * to_string.hpp - Provides compile-time integer-to-string conversion.
 * Written by Clyne Sullivan.
 * https://github.com/tcsullivan/constexpr-to-string
 */

#ifndef TCSULLIVAN_TO_STRING_HPP_
#define TCSULLIVAN_TO_STRING_HPP_

#include <cstdint>
#include <string>

namespace cpie
{
    namespace mpl
    {
        namespace utls
        {
            template <std::intmax_t N>
            inline constexpr static const std::string itos();
        }
    }
}

#include "to_string.inl"

#endif // TCSULLIVAN_TO_STRING_HPP_