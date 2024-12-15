#ifndef CPIE_MPL_CORE_VIRTUAL_PRIMARY_TEMPLATE_TRACE_HXX
#define CPIE_MPL_CORE_VIRTUAL_PRIMARY_TEMPLATE_TRACE_HXX

namespace cpie
{
    namespace traits
    {
        template <typename T>
        struct trace;
    }

    namespace concepts
    {
        template<typename T>
        concept tracible = requires { typename traits::trace<T>::type; };
    } // namespace concepts
    
    template <typename T>
    constexpr void trace(unsigned int);

    template <typename T>
    constexpr void trace(T &&v);

} /*end cpie*/

#endif