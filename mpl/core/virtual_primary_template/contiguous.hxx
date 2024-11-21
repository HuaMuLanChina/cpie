#ifndef CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_CONTIGUOUS_HXX
#define CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_CONTIGUOUS_HXX

namespace cpie::mpl
{
    namespace traits
    {
        template <typename T>
        struct is_contiguous;
    }

    template <typename T>
    bool constexpr is_contiguous_v = traits::is_contiguous<T>::value;

} /*end cpie*/

#endif // CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_DATA_PTR_HPP