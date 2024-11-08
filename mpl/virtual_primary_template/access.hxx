#ifndef CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_ACESSE_HXX
#define CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_ACESSE_HXX

#include <utility>
#include "value_type.hpp"
#include "mpl/common_defines.hpp"
#include "mpl/shape.hxx"
#include "dimension.hpp"

namespace cpie::mpl
{
    namespace traits
    {
        /*
            field access
        */
        template <typename T, t_dimension... K>
        struct access;

        template <typename T, typename Seq>
        struct access_by_seq;
    }

    //-------------------------------------------------------------------------------------------

    template <t_dimension K, typename T>
        requires((shape_idx::prod_v<dimension_t<T>>) > K)
    decltype(auto) constexpr get(const T &p); // decltype(auto) keep reference to avoid returned decayed-reference as local to return in calling stack;

    template <t_dimension... K, typename T>
        requires(concepts::PieSelect<shape_idx::select<K...>, dimension_t<T>> && (sizeof...(K) > 1))
    decltype(auto) constexpr get(const T &p); // decltype(auto) keep reference to avoid returned decayed-reference as local to return in calling stack;

    template <concepts::PieDimensionSeq Tselect, typename T>
        requires(Tselect::size() > 1 ? concepts::PieSelect<Tselect, dimension_t<T>> : ((shape_idx::prod_v<dimension_t<T>>) > shape_idx::front_t<Tselect>::value))
    decltype(auto) constexpr get(const T &p); // decltype(auto) keep reference to avoid returned decayed-reference as local to return in calling stack;

    //-------------------------------------------------------------------------------------------

    template <t_aselect K, typename T>
    decltype(auto) constexpr aget(const T &p); // decltype(auto) keep reference to avoid returned decayed-reference as local to return in calling stack;

    template <t_aselect... K, typename T>
        requires(sizeof...(K) > 1)
    decltype(auto) constexpr aget(const T &p); // decltype(auto) keep reference to avoid returned decayed-reference as local to return in calling stack;

    template <concepts::PieAselectSeq Taselect, typename T>
    decltype(auto) constexpr aget(const T &p); // decltype(auto) keep reference to avoid returned decayed-reference as local to return in calling stack;

    //-------------------------------------------------------------------------------------------

    template <t_dimension K, typename T>
        requires((shape_idx::prod_v<dimension_t<T>>) > K)
    void set(T &p, const value_type_t<T> &v);

    template <t_dimension... K, typename T>
        requires(concepts::PieSelect<shape_idx::select<K...>, dimension_t<T>> && (sizeof...(K) > 1))
    void set(T &p, const value_type_t<T> &v);

    template <concepts::PieDimensionSeq IdxSeq, typename T>
        requires(IdxSeq::size() > 1 ? concepts::PieSelect<IdxSeq, dimension_t<T>> : ((shape_idx::prod_v<dimension_t<T>>) > shape_idx::front_t<IdxSeq>::value))
    void set(T &p, const value_type_t<T> &v);

    //-------------------------------------------------------------------------------------------

    template <t_aselect K, typename T>
    void aset(T &p, const value_type_t<T> &v);

    template <t_aselect... K, typename T>
        requires(sizeof...(K) > 1)
    void aset(T &p, const value_type_t<T> &v);

    template <concepts::PieAselectSeq IdxSeq, typename T>
    void aset(T &p, const value_type_t<T> &v);
} /*end cpie::mpl*/

#endif