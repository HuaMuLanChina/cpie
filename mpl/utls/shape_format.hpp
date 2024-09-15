#ifndef CPIE_MPL_UTLS_SHAPE_FORMAT_HPP
#define CPIE_MPL_UTLS_SHAPE_FORMAT_HPP

#include <string>

namespace cpie
{
    namespace mpl
    {
        namespace utls
        {
            template <typename _T>
            constexpr std::string shape_format(const _T &v);
        } // namespace utls
    } // namespace mpl
} // namespace cpie

#include "shape_format.inl"

#endif