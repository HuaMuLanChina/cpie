#ifndef CPIE_MPL_TENSOR_VIEWS_TO_TENSOR_HXX
#define CPIE_MPL_TENSOR_VIEWS_TO_TENSOR_HXX

#include "mpl/virtual_primary_template.hpp"

namespace cpie
{
    template <concepts::PieTensorLikeRef T>
    _NODISCARD constexpr auto to_tensor(T &&);

    namespace operators::pipes
    {
        namespace details
        {
            struct dummy_to_tensorT;
        } // namespace details

        constexpr auto to_tensor();

        template <concepts::PieTensorLikeRef T>
        constexpr auto operator|(T &&, details::dummy_to_tensorT dummy);
    } // namespace operators::pipes

} // namespace cpie

#endif // CPIE_MPL_TENSOR_VIEWS_TO_TENSOR_HXX