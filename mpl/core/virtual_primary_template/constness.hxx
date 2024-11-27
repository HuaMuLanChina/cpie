#ifndef CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_CONSTNESS_HXX
#define CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_CONSTNESS_HXX

namespace cpie::mpl
{
    namespace traits
    {
        template <typename T>
        struct is_const;
    }

    template <typename T>
    bool constexpr is_const_v = traits::is_const<T>::value;

    namespace concepts
    {
        template <typename T>
        concept PieConstTensorLike = is_const_v<T>;

        template <typename T>
        concept PieNonConstTensorLike = !PieConstTensorLike<T>;

    } // namespace concepts
} /*end cpie*/

#endif // CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_CONSTNESS_HPP