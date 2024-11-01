#ifndef CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_ACESSE_HPP
#define CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_ACESSE_HPP

#include <utility>
#include "value_type.hpp"
#include "mpl/common_defines.hpp"
#include "mpl/shape.hpp"
#include "dimension.hpp"

namespace cpie::mpl
{
    namespace traits
    {
        /*
            field access
        */
        template <typename T, t_dimension... K>
        struct access
        {
            PIE_MPL_NO_INIT(T)
        };

        template <typename T, typename Seq>
        struct access_by_seq
        {
            PIE_MPL_NO_INIT(T)
        };

        template <typename T, t_dimension... K>
        struct access_by_seq<T, std::integer_sequence<t_dimension, K...>> : access<T, K...>
        {
        };

    }

    template <t_dimension K, typename T>
        requires((shape_idx::prod_v<dimension_t<T>>) > K)
    decltype(auto) constexpr get(const T &p) // decltype(auto) keep reference to avoid returned decayed-reference as local to return in calling stack;
    {
        return traits::access<T, K>::get(p);
    }

    template <t_dimension... K, typename T>
        requires(concepts::PieSelect<shape_idx::select<K...>, dimension_t<T>> && (sizeof...(K) > 1))
    decltype(auto) constexpr get(const T &p) // decltype(auto) keep reference to avoid returned decayed-reference as local to return in calling stack;
    {
        return traits::access<T, K...>::get(p);
    }

    // template <typename IdxSeq, typename T>
    //     requires(IdxSeq::size() == 1 && ((shape_idx::prod_v<dimension_t<T>>) > shape_idx::front_t<IdxSeq>::value))
    // decltype(auto) constexpr get(const T &p) // decltype(auto) keep reference to avoid returned decayed-reference as local to return in calling stack;
    // {
    //     return traits::access_by_seq<T, IdxSeq>::get(p);
    // }

    template <typename IdxSeq, typename T>
        requires(IdxSeq::size() > 1 ? concepts::PieSelect<IdxSeq, dimension_t<T>> : ((shape_idx::prod_v<dimension_t<T>>) > shape_idx::front_t<IdxSeq>::value))
    decltype(auto) constexpr get(const T &p) // decltype(auto) keep reference to avoid returned decayed-reference as local to return in calling stack;
    {
        return traits::access_by_seq<T, IdxSeq>::get(p);
    }

    template <t_dimension K, typename T>
        requires((shape_idx::prod_v<dimension_t<T>>) > K)
    void set(T &p, const value_type_t<T> &v)
    {
        traits::access<T, K>::set(p, v);
    }

    template <t_dimension... K, typename T>
        requires(concepts::PieSelect<shape_idx::select<K...>, dimension_t<T>> && (sizeof...(K) > 1))
    void set(T &p, const value_type_t<T> &v)
    {
        traits::access<T, K...>::set(p, v);
    }

    template <typename IdxSeq, typename T>
        requires(IdxSeq::size() > 1 ? concepts::PieSelect<IdxSeq, dimension_t<T>> : ((shape_idx::prod_v<dimension_t<T>>) > shape_idx::front_t<IdxSeq>::value))
    void set(T &p, const value_type_t<T> &v)
    {
        traits::access_by_seq<T, IdxSeq>::set(p, v);
    }
} /*end cpie::mpl*/

#endif