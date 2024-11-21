
#include "mpl/common_defines.hxx"
#include "mpl/core/idx_sequence.hpp"

namespace cpie::mpl
{
    template <typename T>
    struct dimension : traits::dimension<std::remove_const_t<T>>
    {
    };

} /*end cpie::mpl*/