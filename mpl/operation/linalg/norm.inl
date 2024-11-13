#include "order.hpp"
#include "mpl/operation/math/sum.hpp"

namespace cpie::mpl::linalg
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
                auto sqrt_mag = [](auto i)
                { return std::pow(std::abs(i), _Ord); };
                auto x = x_unary(v, sqrt_mag);
                return std::pow(math::sum(x), 1. / _Ord);
            }
        };

        // max(abs(x))
        template <>
        struct vector_norm<INF>
        {
            template <typename T>
            inline static auto result(const T &v)
            {
                auto x = x_unary<functional::unary::abs>(v);
                return math::max(x);
            }
        };

        // min(abs(x))
        template <>
        struct vector_norm<inf>
        {
            template <typename T>
            inline static auto result(const T &v)
            {
                auto x = x_unary<functional::unary::abs>(v);
                return math::min(x);
            }
        };

        template <typename Ord>
        struct matrix_normT;

        // Frobenius norm
        template <>
        struct matrix_normT<fro>
        {
            template <typename T>
            inline static auto result(const T &v)
            {
                auto sqrt_mag = [](auto i)
                { return std::pow(std::abs(i), 2); };
                auto x = x_unary(v, sqrt_mag);
                return std::pow(math::sum(x), 1. / 2);
            }
        };

        // max(sum(abs(x), axis=0))
        template <>
        struct matrix_normT<ord<1>>
        {
            template <typename T>
            inline static auto result(const T &v)
            {
                auto x = x_unary<functional::unary::abs>(v);
                auto sum = math::sum<0>(x);
                return math::max(sum);
            }
        };

        // min(sum(abs(x), axis=0))
        template <>
        struct matrix_normT<ord<-1>>
        {
            template <typename T>
            inline static auto result(const T &v)
            {
                auto x = x_unary<functional::unary::abs>(v);
                auto sum = math::sum<0>(x);
                return math::min(sum);
            }
        };

        // max(sum(abs(x), axis=0))
        template <>
        struct matrix_normT<ord<2>>
        {
            template <typename T>
            inline static auto result(const T &v)
            {
                PIE_MPL_NOT_IMPLIMENTED(T)
            }
        };

        // min(sum(abs(x), axis=0))
        template <>
        struct matrix_normT<ord<-2>>
        {
            template <typename T>
            inline static auto result(const T &v)
            {
                PIE_MPL_NOT_IMPLIMENTED(T)
            }
        };

        // max(sum(abs(x), axis=1))
        template <>
        struct matrix_normT<INF>
        {
            template <typename T>
            inline static auto result(const T &v)
            {
                auto x = x_unary<functional::unary::abs>(v);
                auto sum = math::sum<1>(x);
                return math::max(sum);
            }
        };

        // min(sum(abs(x), axis=1))
        template <>
        struct matrix_normT<inf>
        {
            template <typename T>
            inline static auto result(const T &v)
            {
                auto x = x_unary<functional::unary::abs>(v);
                auto sum = math::sum<1>(x);
                return math::min(sum);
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

    template <t_ord_num O, typename T>
    inline constexpr auto norm(const T &v)
    {
        return details::normT<ord<O>>::result(v);
    }

    template <typename O, typename T>
    inline constexpr auto norm(const T &v)
    {
        return details::normT<O>::result(v);
    };

    // template <t_axis AXIS, typename Ord, typename T>
    // inline constexpr auto norm(const T &v)
    // {
    // }

    // template <t_axis AXIS0, t_axis AXIS1, typename Ord, typename T>
    // inline constexpr auto norm(const T &v)
    // {
    //     PIE_MPL_NOT_IMPLIMENTED(T);
    // }
}