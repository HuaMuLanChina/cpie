#include "mpl/tensor/tensor.hxx"

namespace cpie::mpl::views
{
    template <concepts::PieTensorLike T>
    constexpr auto to_tensor(const T &) 
    {
    };

    template <concepts::PieTensorLike T>
    constexpr auto to_Tensor(const T &) {};
} // namespace cpie::mpl::views