#include "mpl/tensor/tensor.hxx"

namespace cpie
{
    namespace traits
    {
#ifndef CPIE_USE_CUSTOM_MAKE
        template <typename Type, typename Shape>
        struct make
        {
            using type = tensor<Type, Shape>;

            template <typename T>
            constexpr inline auto operator()(T &&v)
            {
                return type{v};
            }
        };
#endif
    } // namespace traits

    template <typename T>
    constexpr inline auto __make_from_tensor_like(T &&v)
    {
        return traits::make<value_type_t<T>, dimension_t<T>>{}(v);
    }
} // namespace cpie
