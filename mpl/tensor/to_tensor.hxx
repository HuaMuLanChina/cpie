#ifndef CPIE_MPL_TENSOR_VIEWS_TO_TENSOR_HXX
#define CPIE_MPL_TENSOR_VIEWS_TO_TENSOR_HXX

#include "mpl/virtual_primary_template.hpp"

namespace cpie::mpl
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

    namespace operators::pipes
    {
        namespace details
        {
            struct dummy_to_tensorT;
        } // namespace details

        constexpr auto to_tensor();

        template <mem_order Order = mem_order::col_major, concepts::PieTensorLike T>
        constexpr auto operator|(const T &, details::dummy_to_tensorT dummy);
    } // namespace operators::pipes

} // namespace cpie::mpl

#endif // CPIE_MPL_TENSOR_VIEWS_TO_TENSOR_HXX