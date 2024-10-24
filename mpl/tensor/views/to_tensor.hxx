#ifndef CPIE_MPL_TENSOR_VIEWS_TO_TENSOR_HXX
#define CPIE_MPL_TENSOR_VIEWS_TO_TENSOR_HXX

#include "mpl/virtual_primary_template.hpp"

namespace cpie::mpl::views
{
    template <concepts::PieTensorLike T>
    constexpr auto to_tensor(const T &);

    template <concepts::PieTensorLike T>
    constexpr auto to_Tensor(const T &);
} // namespace cpie::mpl::views

#endif // CPIE_MPL_TENSOR_VIEWS_TO_TENSOR_HXX