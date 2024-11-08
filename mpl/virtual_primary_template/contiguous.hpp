#ifndef CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_CONTIGUOUS_HPP
#define CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_CONTIGUOUS_HPP

namespace cpie
{
    namespace mpl
    {
        namespace traits
        {
            template <typename T>
            struct is_contiguous : std::false_type
            {
            };
        }

        template <typename T>
        bool constexpr is_contiguous_v = traits::is_contiguous<T>::value;

    } /*end mpl*/
} /*end cpie*/

#endif // CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_DATA_PTR_HPP