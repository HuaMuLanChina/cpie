#ifndef CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_VIEWS_HXX
#define CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_VIEWS_HXX

namespace cpie::mpl
{
    namespace traits
    {
        template <typename T>
        struct is_view;
    }

    template <typename T>
    bool constexpr is_view_v = traits::is_view<std::remove_const_t<T>>::value;

    namespace concepts
    {
        template <typename T>
        concept PieView = is_view_v<T>;

        template <typename T>
        concept PieNonView = !PieView<T>;

        template <typename T>
        concept PieViewMoveConstructible = concepts::PieView<T> || concepts::PieArithmetic<T>;

    } // namespace concepts
} /*end cpie::mpl*/

#endif // CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_VIEWS_HPP