
#include "mpl/algorithm/accumulate.hxx"

namespace cpie::mpl::math::linalg
{
    template <typename Ord, typename T>
    inline constexpr auto norm(T &v) 
    {
        alg::accumulate<>(v);
    };

    template <t_axis AXIS, typename Ord, typename T>
    inline constexpr auto norm(T &v)
    {
    }
}