#ifndef CPIE_MPL_TENSOR_VIEWS_TO_TENSOR_HXX
#define CPIE_MPL_TENSOR_VIEWS_TO_TENSOR_HXX

#include "mpl/virtual_primary_template.hpp"

namespace cpie::mpl::views
{
    namespace details
    {
        template <concepts::PieTensorLike T, mem_order Order = mem_order::col_major>
        struct to_tensorT;

        template <concepts::PieTensorLike T, mem_order Order = mem_order::col_major>
        struct to_TensorT;
    } // namespace details

    template <concepts::PieTensorLike T, mem_order Order = mem_order::col_major>
    using to_tensor_t = typename details::to_tensorT<T, Order>::type;

    template <concepts::PieTensorLike T, mem_order Order = mem_order::col_major>
    using to_Tensor_t = typename details::to_TensorT<T, Order>::type;

    template <mem_order Order = mem_order::col_major, concepts::PieTensorLike T>
    _NODISCARD constexpr auto to_tensor(const T &);

    // template <mem_order Order = mem_order::col_major, concepts::PieTensorLike T, typename F = to_tensor<Order, T>>
    // auto operator|(T &&, F);

} // namespace cpie::mpl::views

#endif // CPIE_MPL_TENSOR_VIEWS_TO_TENSOR_HXX