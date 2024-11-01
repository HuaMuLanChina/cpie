
#include "mpl/algorithm/sum.hpp"
#include "order.hpp"

namespace cpie::mpl::math::linalg
{
    namespace details
    {
        template <typename Ord>
        struct vector_norm;

        template <int _Ord>
        struct vector_norm<ord<_Ord>>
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

        //max(abs(x))
        template <>
        struct vector_norm<INF>
        {
            template <typename T>
            inline static auto result(const T &v)
            {
                using value_type = value_type_t<T>;
                auto x = x_sub<functional::unary::abs>(v);
                return value_type(alg::max(x));
            }
        };

        //min(abs(x))
        template <>
        struct vector_norm<inf>
        {
            template <typename T>
            inline static auto result(const T &v)
            {
                using value_type = value_type_t<T>;
                auto x = x_sub<functional::unary::abs>(v);
                return value_type(alg::min(x));
            }
        };

        template <typename Ord>
        struct matrix_normT;

        //Frobenius norm
        template <>
        struct matrix_normT<fro>
        {
            template <typename T>
            inline static auto result(const T &v)
            {
                using value_type = value_type_t<T>;
                auto sqrt_mag = [](auto i)
                { return std::pow(std::abs(i), 2); };
                auto x = x_unary(v, sqrt_mag);
                return value_type(std::pow(alg::sum(x), 1. / 2));
            }
        };

        //max(sum(abs(x), axis=0))
        template <>
        struct matrix_normT<ord<1>>
        {
            template <typename T>
            inline static auto result(const T &v)
            {
                auto x = x_unary<functional::unary::abs>(v);
                auto sum = alg::sum<0>(x);
                return alg::max(sum);
            }
        };

        //min(sum(abs(x), axis=0))
        template <>
        struct matrix_normT<ord<-1>>
        {
            template <typename T>
            inline static auto result(const T &v)
            {
                auto x = x_unary<functional::unary::abs>(v);
                auto sum = alg::sum<0>(x);
                return alg::min(sum);
            }
        };

        //max(sum(abs(x), axis=1))
        template <>
        struct matrix_normT<INF>
        {
            template <typename T>
            inline static auto result(const T &v)
            {
                auto x = x_unary<functional::unary::abs>(v);
                auto sum = alg::sum<1>(x);
                return alg::max(sum);
            }
        };

        //min(sum(abs(x), axis=1))
        template <>
        struct matrix_normT<inf>
        {
            template <typename T>
            inline static auto result(const T &v)
            {
                auto x = x_unary<functional::unary::abs>(v);
                auto sum = alg::sum<1>(x);
                return alg::min(sum);
            }
        };

        /*sum(abs(x)**ord)**(1./ord)*/
        template <typename Ord>
        struct normT
        {
            template <typename T>
            inline static auto result(const T &v)
            {
                if constexpr (dimension_t<T>::size() == 1)
                {
                    return vector_norm<Ord>::result(v);
                }
                else
                    return matrix_normT<Ord>::result(v);
            }
        };

    } // namespace details

    template <typename Ord, typename T>
    inline constexpr auto norm(const T &v)
    {
        return details::normT<Ord>::result(v);
    };

    template <t_axis AXIS, typename Ord, typename T>
    inline constexpr auto norm(const T &v)
    {
    }

    template <t_axis AXIS0, t_axis AXIS1, typename Ord, typename T>
    inline constexpr auto norm(const T &v)
    {
        PIE_MPL_NOT_IMPLIMENTED(T);
    }
}