#include "mpl/tensor/tensor.hxx"

namespace cpie::mpl::views
{
    namespace details
    {
        template <concepts::PieTensorLike T, mem_order Order>
        struct to_tensorT
        {
            using type = tensor<value_type_t<T>, dimension_t<T>, Order>;
        };

        template <concepts::PieTensorLike T, mem_order Order>
        struct to_TensorT
        {
            using type = Tensor<value_type_t<T>, dimension_t<T>, Order>;
        };
    } // namespace details

    template <mem_order Order, concepts::PieTensorLike T>
    constexpr auto to_tensor(const T &v)
    {
        using result_type = to_tensor_t<T, Order>;
        return result_type{v};
    };

    // template <mem_order Order, concepts::PieTensorLike T, typename F>
    // auto operator|(T &&v, F)
    // {
    //     return F(std::forward<T>(v));
    // };
} // namespace cpie::mpl::views