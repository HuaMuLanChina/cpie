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

    //-------------------------------------------------------------------------------------------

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

    template <concepts::PieDimensionSeq Tselect, typename T>
        requires(Tselect::size() > 1 ? concepts::PieSelect<Tselect, dimension_t<T>> : ((shape_idx::prod_v<dimension_t<T>>) > shape_idx::front_t<Tselect>::value))
    decltype(auto) constexpr get(const T &p) // decltype(auto) keep reference to avoid returned decayed-reference as local to return in calling stack;
    {
        return traits::access_by_seq<T, Tselect>::get(p);
    }

    //-------------------------------------------------------------------------------------------

    template <t_aselect K, typename T>
    decltype(auto) constexpr aget(const T &p) // decltype(auto) keep reference to avoid returned decayed-reference as local to return in calling stack;
    {
        constexpr t_dimension real_K = (K >= 0) ? K : K + shape_idx::prod_v<dimension_t<T>>;
        return get<real_K>(p);
    }

    template <t_aselect... K, typename T>
        requires(sizeof...(K) > 1)
    decltype(auto) constexpr aget(const T &p) // decltype(auto) keep reference to avoid returned decayed-reference as local to return in calling stack;
    {
        using Taselect = shape_idx::aselect<K...>;
        return get<shape_idx::asel2sel_t<dimension_t<T>, Taselect>>(p);
    }

    template <concepts::PieAselectSeq Taselect, typename T>
    decltype(auto) constexpr aget(const T &p) // decltype(auto) keep reference to avoid returned decayed-reference as local to return in calling stack;
    {
        return get<shape_idx::asel2sel_t<dimension_t<T>, Taselect>>(p);
    }

    //-------------------------------------------------------------------------------------------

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

    template <concepts::PieDimensionSeq IdxSeq, typename T>
        requires(IdxSeq::size() > 1 ? concepts::PieSelect<IdxSeq, dimension_t<T>> : ((shape_idx::prod_v<dimension_t<T>>) > shape_idx::front_t<IdxSeq>::value))
    void set(T &p, const value_type_t<T> &v)
    {
        traits::access_by_seq<T, IdxSeq>::set(p, v);
    }

    //-------------------------------------------------------------------------------------------

    template <t_aselect K, typename T>
    void aset(T &p, const value_type_t<T> &v)
    {
        constexpr t_dimension real_K = (K >= 0) ? K : K + shape_idx::prod_v<dimension_t<T>>;
        set<real_K>(p, v);
    }

    template <t_aselect... K, typename T>
        requires(sizeof...(K) > 1)
    void aset(T &p, const value_type_t<T> &v)
    {
        using Taselect = shape_idx::aselect<K...>;
        set<Taselect>(p, v);
    }

    template <concepts::PieAselectSeq IdxSeq, typename T>
    void aset(T &p, const value_type_t<T> &v)
    {
        set<shape_idx::asel2sel_t<dimension_t<T>, IdxSeq>>(p, v);
    }
} /*end cpie::mpl*/

#endif