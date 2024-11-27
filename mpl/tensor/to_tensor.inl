#include "mpl/tensor/tensor.hxx"

namespace cpie::mpl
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

    namespace operators::pipes
    {
        namespace details
        {
            struct dummy_to_tensorT
            {
                template <mem_order Order, concepts::PieTensorLike T>
                _NODISCARD constexpr auto operator()(const T &v) const
                {
                    return cpie::mpl::to_tensor<Order, T>(v);
                }
            };
        } // namespace details

        constexpr auto to_tensor()
        {
            return details::dummy_to_tensorT{};
        }

        template <mem_order Order, concepts::PieTensorLike T>
        constexpr auto operator|(const T &v, details::dummy_to_tensorT dummy)
        {
            return dummy.template operator()<Order>(v);
        }
    }

} // namespace cpie::mpl