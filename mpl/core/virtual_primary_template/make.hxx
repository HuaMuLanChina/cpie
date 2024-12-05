#ifndef CPIE_MPL_CORE_VIRTUAL_PRIMARY_TEMPLATE_MAKE_HXX
#define CPIE_MPL_CORE_VIRTUAL_PRIMARY_TEMPLATE_MAKE_HXX

namespace cpie
{
    namespace traits
    {
        template <typename Type, typename Shape>
        struct make;
    } // namespace traits

    template <typename Type, typename Shape>
    using make_tensor_like_t = traits::make<Type, Shape>::type;

    template <typename TensorLike>
    using make_from_tensor_like_t = traits::make<value_type_t<TensorLike>, dimension_t<TensorLike>>::type;

    template <typename TensorLike>
    constexpr inline auto __make_from_tensor_like(TensorLike &&v);
}

#endif // CPIE_MPL_CORE_VIRTUAL_PRIMARY_TEMPLATE_MAKE_HXX