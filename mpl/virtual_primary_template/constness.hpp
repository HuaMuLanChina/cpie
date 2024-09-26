#ifndef CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_CONSTNESS_HPP
#define CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_CONSTNESS_HPP

namespace cpie
{
    namespace mpl
    {
        namespace traits
        {
            template <typename T>
            struct is_const;
        }

        template <typename T>
        bool constexpr is_const_v = traits::is_const<T>::value;
    } /*end mpl*/
} /*end cpie*/

#endif//CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_CONSTNESS_HPP