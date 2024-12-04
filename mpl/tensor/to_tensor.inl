#include "mpl/tensor/tensor.hxx"

namespace cpie
{
    template <concepts::PieTensorLikeRef T>
    constexpr auto to_tensor(T &&v)
    {
        using result_type = make_t<value_type_t<T>, dimension_t<T>>;
        return result_type{std::forward<T>(v)};
    };

    namespace operators::pipes
    {
        namespace details
        {
            struct dummy_to_tensorT
            {
                template <concepts::PieTensorLikeRef T>
                _NODISCARD constexpr auto operator()(T &&v) const
                {
                    return cpie::to_tensor(std::forward<T>(v));
                }
            };
        } // namespace details

        constexpr auto to_tensor()
        {
            return details::dummy_to_tensorT{};
        }

        template <concepts::PieTensorLikeRef T>
        constexpr auto operator|(T &&v, details::dummy_to_tensorT dummy)
        {
            return dummy.template operator()(std::forward<T>(v));
        }
    }

} // namespace cpie