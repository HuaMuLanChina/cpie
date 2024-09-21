#ifndef CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_VIEWS_HPP
#define CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_VIEWS_HPP

namespace cpie
{
    namespace mpl
    {
        namespace traits
        {
            template <typename T>
            struct view;

            template <typename T>
            struct const_view;
        }

        template <typename T>
        using is_view = traits::view<T>::value;

        template <typename T>
        using is_const_view = traits::const_view<T>::value;
    } /*end mpl*/
} /*end cpie*/

#endif//CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_VIEWS_HPP