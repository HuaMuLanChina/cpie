#ifndef CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_BIJECTIVE_HXX
#define CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_BIJECTIVE_HXX
namespace cpie::mpl
{
    namespace traits
    {
        template <typename T>
        struct is_bijective;
    }

    template <typename T>
    bool constexpr is_bijective_v = traits::is_bijective<T>::value;

    namespace concepts
    {
        template <typename T>
        concept PieBijective = is_bijective_v<T>;

        template <typename T>
        concept PieNonBijective = !is_bijective_v<T>;

    } // namespace concepts
} /*end cpie*/
#endif