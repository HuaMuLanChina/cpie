#ifndef CPIE_MPL_CORE_VIRTUAL_PRIMARY_TEMPLATE_MAKE_HXX
#define CPIE_MPL_CORE_VIRTUAL_PRIMARY_TEMPLATE_MAKE_HXX

namespace cpie
{
    namespace traits
    {
        template <typename Type, typename Shape>
        struct make;
    } // namespace traits

    template <typename Type, typename Shape>
    using make_t = traits::make<Type, Shape>::type;

}

#endif // CPIE_MPL_CORE_VIRTUAL_PRIMARY_TEMPLATE_MAKE_HXX