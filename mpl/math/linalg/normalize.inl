
#include "mpl/algorithm/accumulate.hxx"

namespace cpie::mpl::math::linalg
{
    namespace details
    {
        /*sum(abs(x)**ord)**(1./ord)*/
        template <typename Ord, typename T>
        struct normalT;
        
    } // namespace details

    template <typename Ord, typename T>
    inline constexpr auto norm(T &v)
    {
    };

    template <t_axis AXIS, typename Ord, typename T>
    inline constexpr auto norm(T &v)
    {
    }

    template <t_axis AXIS0, t_axis AXIS1, typename Ord, typename T>
    inline constexpr auto norm(T &v)
    {
        PIE_GEOMETRY_MPL_NOT_IMPLIMENTED(T);
    }
}