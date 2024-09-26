#ifndef CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_VIEWS_HPP
#define CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_VIEWS_HPP

namespace cpie
{
    namespace mpl
    {
        namespace traits
        {
            template <typename T>
            struct is_view;

            template <typename T>
            struct is_const_view;
        }

        template <typename T>
        bool constexpr is_view_v = traits::is_view<T>::value;

        template <typename T>
        bool constexpr is_const_view_v = traits::is_const_view<T>::value;
    } /*end mpl*/
} /*end cpie*/

#endif//CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_VIEWS_HPP