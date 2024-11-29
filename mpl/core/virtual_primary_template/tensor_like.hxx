#ifndef CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_TENSOR_LIKE_HXX
#define CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_TENSOR_LIKE_HXX

namespace cpie::mpl
{
    namespace traits
    {
        template <typename T>
        struct is_tensor_like;
    }

    template <typename T>
    constexpr bool is_tensor_like_v = traits::is_tensor_like<std::remove_const_t<T>>::value;

    namespace concepts
    {
        template <typename T>
        concept PieTensorLike = is_tensor_like_v<T>;

        template <typename T>
        concept PieTensorLikeRef = is_tensor_like_v<std::remove_reference_t<T>>;

    } // namespace concepts

} /*end cpie::mpl*/
#endif