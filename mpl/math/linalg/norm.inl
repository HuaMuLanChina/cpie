
#include "mpl/algorithm/sum.hpp"
#include "order.hpp"

namespace cpie::mpl::math::linalg
{
    namespace details
    {
        template <typename Ord>
        struct vector_normalT;

        template <int _Ord>
        struct vector_normalT<ord<_Ord>>
        {
            template <typename T>
            inline static auto result(const T &v)
            {
                using value_type = value_type_t<T>;
                auto sqrt_mag = [](auto i)
                { return std::pow(std::abs(i), _Ord); };
                auto x = x_unary(v, sqrt_mag);
                return value_type(std::pow(alg::sum(x), 1. / _Ord));
            }
        };

        template <typename Ord>
        struct matrix_normalT
        {
            template <typename T>
            inline static auto result(const T &v)
            {
                auto x = x_unary<functional::unary::abs>(v);
                auto sum = alg::sum<0>(x);
                return alg::max(sum, get<0>(sum));
            }
        };

        /*sum(abs(x)**ord)**(1./ord)*/
        template <typename Ord>
        struct normalT
        {
            template <typename T>
            inline static auto result(const T &v)
            {
                if constexpr (dimension_t<T>::size() == 1)
                {
                    return vector_normalT<Ord>::result(v);
                }
                else
                    return matrix_normalT<Ord>::result(v);
            }
        };

    } // namespace details

    template <typename Ord, typename T>
    inline constexpr auto norm(const T &v)
    {
        return details::normalT<Ord>::result(v);
    };

    template <t_axis AXIS, typename Ord, typename T>
    inline constexpr auto norm(const T &v)
    {
    }

    template <t_axis AXIS0, t_axis AXIS1, typename Ord, typename T>
    inline constexpr auto norm(const T &v)
    {
        PIE_GEOMETRY_MPL_NOT_IMPLIMENTED(T);
    }
}