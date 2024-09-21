#ifndef DPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_REPR_HXX
#define DPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_REPR_HXX

namespace cpie
{
    namespace mpl
    {
        namespace traits
        {
            template <typename T>
            struct repr;
        }

        template <typename T>
        constexpr void repr(const T&v);
    }
}

#endif//DPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_REPR_HXX