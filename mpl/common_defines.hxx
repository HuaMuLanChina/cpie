#ifndef CPIE_MPL_COMMON_DEFINES_HPP
#define CPIE_MPL_COMMON_DEFINES_HPP

// #include <cstddef>
#include <stddef.h>

#ifdef _MSC_VER
#define MSVC_ONLY
#endif

#ifdef __clang__
#define CLANG_ONLY
#endif

#ifdef __GNUC__
#ifndef __clang__
#define GCC_ONLY
#endif
#endif

// long name wish no confliction
#define PIE_MPL_NO_INIT(T) static_assert(sizeof(T) == 0);
#define PIE_MPL_NOT_IMPLIMENTED(T) PIE_MPL_NO_INIT(T)
#define _NODISCARD [[nodiscard]]
#define _MAYBE_UNUSED [[maybe_unused]]

namespace cpie
{
    namespace mpl
    {
        using t_dimension = size_t;
        using t_axis = int;
        using t_real_axis = size_t;
        using t_ord_num = int;
        using t_aselect = int; // slice range select index support index<0 signed type
        using t_astep = int; // slice range steps support step<0 signed type
    } // namespace mpl
} // namespace cpie

#endif // CPIE_MPL_COMMON_DEFINES_HPP