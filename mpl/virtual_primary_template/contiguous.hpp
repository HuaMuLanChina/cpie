#ifndef CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_CONTIGUOUS_HPP
#define CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_CONTIGUOUS_HPP

namespace cpie
{
    namespace mpl
    {
        namespace traits
        {
            template <typename T>
            struct contiguous;
        }

        template<typename T>
        using is_contiguous_v = traits::contiguous<T>::value;

    } /*end mpl*/
} /*end cpie*/

#endif//CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_DATA_PTR_HPP