#ifndef CPIE_MPL_TENSOR_TENSOR_TO_RANGE_HXX
#define CPIE_MPL_TENSOR_TENSOR_TO_RANGE_HXX

#include "mpl/shape.hpp"
#include "mpl/slice.hpp"
#include "mpl/virtual_primary_template.hpp"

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

#endif