#ifndef CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_VIEWS_HPP
#define CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_VIEWS_HPP

namespace cpie::mpl
{
    namespace traits
    {
        template <typename T>
        struct is_view : std::false_type
        {
        };
    }

    template <typename T>
    bool constexpr is_view_v = traits::is_view<T>::value;

    namespace concepts
    {
        template <typename T>
        concept PieView = is_view_v<T>;

    } // namespace concepts
} /*end cpie::mpl*/

#endif // CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_VIEWS_HPP