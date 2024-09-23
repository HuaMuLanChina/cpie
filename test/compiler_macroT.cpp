#include "compiler_macroT.hpp"

#include "mpl/mpl_common_defines.hpp"
#include <iostream>

void test_compiler_macro()
{
#ifdef GCC_ONLY
    std::cout << "GCC_ONLY" << std::endl;
#endif

#ifdef CLANG_ONLY
    std::cout << "CLANG_ONLY" << std::endl;
#endif

#ifdef MSVC_ONLY
    std::cout << "MSVC_ONLY" << std::endl;
#endif
}