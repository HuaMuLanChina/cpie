#ifndef CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_TENSOR_LIKE_HPP
#define CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_TENSOR_LIKE_HPP

namespace cpie::mpl
{
    namespace traits
    {
        template <typename T>
        struct is_tensor_like : std::false_type
        {
        };
    }

    template <typename T>
    constexpr bool is_tensor_like_v = traits::is_tensor_like<std::remove_const_t<T>>::value;

    namespace concepts
    {
        template <typename T>
        concept PieTensorLike = is_tensor_like_v<T>;

    } // namespace concepts

} /*end cpie::mpl*/
#endif