#ifndef CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_CONSTNESS_HPP
#define CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_CONSTNESS_HPP

namespace cpie::mpl
{
    namespace traits
    {
        template <typename T>
        struct is_const : std::false_type
        {
        };
    }

    template <typename T>
    bool constexpr is_const_v = traits::is_const<T>::value;

    namespace concepts
    {
        template <typename T>
        concept PieConstTensorLike = is_const_v<T>;

        template <typename T>
        concept PieNonConstTensorLike = !is_const_v<T>;

    } // namespace concepts
} /*end cpie*/

#endif // CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_CONSTNESS_HPP