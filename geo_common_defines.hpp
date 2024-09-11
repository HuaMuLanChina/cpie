#ifndef PIE_GEOMETRY_GEO_COMMON_DEFINES_HPP
#define PIE_GEOMETRY_GEO_COMMON_DEFINES_HPP

// #include <boost/static_assert.hpp>
#include <type_traits>
#include <string>

namespace cpie
{
    using Uint = unsigned int;

    template <typename T>
    concept NumericF = std::is_same_v<float, T> || std::is_same_v<double, T>;

}

#endif