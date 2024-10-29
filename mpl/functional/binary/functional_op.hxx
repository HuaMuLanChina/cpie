#ifndef CPIE_MPL_FUNCTIONAL_BINARY_FUNCTIONAL_OP_HXX
#define CPIE_MPL_FUNCTIONAL_BINARY_FUNCTIONAL_OP_HXX

#include "mpl/common_defines.hpp"

namespace cpie::mpl::functional::binary
{
    template <typename _Ty, template <typename> class _Tbinary>
    struct flip;

    template <typename _Ty>
    struct pick_1st;

    template <typename _Ty>
    struct pick_2nd;

    template <typename _Ty>
    struct max;

    template <typename _Ty>
    struct min;

    template <typename _Ty>
    struct is_great_than;

    template <typename _Ty>
    struct is_less_than;

    template <typename _Ty>
    struct power;

    template <typename _Ty>
    struct acc_max_format_str_len;

} // namespace cpie::mpl::functional::binary

#endif // CPIE_MPL_FUNCTIONAL_BINARY_FUNCTIONAL_OP_HXX