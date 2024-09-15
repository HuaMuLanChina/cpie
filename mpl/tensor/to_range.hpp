#ifndef PIE_GEOMETRY_MPL_TENSOR_TO_RANGE_HPP
#define PIE_GEOMETRY_MPL_TENSOR_TO_RANGE_HPP

#include "shape.hpp"
#include "slice.hpp"
#include "virtual_primary_template.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace views
        {
            template <typename T, typename slices = void>
            class trange;

            template <typename T>
            class trange<T>;
        } // namespace views
    }
}

#include "to_range.inl"

#endif