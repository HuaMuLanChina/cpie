#include <utility>
#include "value_type.hpp"
#include "mpl/core/shape.hpp"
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
    decltype(auto) constexpr get(const T &p) // decltype(auto) keep reference to avoid returned decayed-reference as local to return in calling stack;
    {
        static_assert((shape_idx::prod_v<dimension_t<T>>) > K, "out of linear range");
        return traits::access<T, K>::get(p);
    }

    template <t_dimension... K, typename T>
        requires(sizeof...(K) > 1)
    decltype(auto) constexpr get(const T &p) // decltype(auto) keep reference to avoid returned decayed-reference as local to return in calling stack;
    {
        static_assert(concepts::PieSelect<shape_idx::select<K...>, dimension_t<T>>, "not valid selection");
        return traits::access<T, K...>::get(p);
    }

    template <concepts::PieDimensionSeq Tselect, typename T>
    decltype(auto) constexpr get(const T &p) // decltype(auto) keep reference to avoid returned decayed-reference as local to return in calling stack;
    {
        static_assert(Tselect::size() > 1 ? concepts::PieSelect<Tselect, dimension_t<T>> : true, "out of shape range");
        static_assert(Tselect::size() > 1 ? true : ((shape_idx::prod_v<dimension_t<T>>) > shape_idx::front_t<Tselect>::value), "out of linear range");
        return traits::access_by_seq<T, Tselect>::get(p);
    }

    //-------------------------------------------------------------------------------------------

    template <t_aselect K, typename T>
    decltype(auto) constexpr Get(const T &p) // decltype(auto) keep reference to avoid returned decayed-reference as local to return in calling stack;
    {
        constexpr t_dimension real_K = (K >= 0) ? K : K + shape_idx::prod_v<dimension_t<T>>;
        return get<real_K>(p);
    }

    template <t_aselect... K, typename T>
        requires(sizeof...(K) > 1)
    decltype(auto) constexpr Get(const T &p) // decltype(auto) keep reference to avoid returned decayed-reference as local to return in calling stack;
    {
        using Taselect = shape_idx::aselect<K...>;
        return get<shape_idx::normalize_selection_t<dimension_t<T>, Taselect>>(p);
    }

    template <concepts::PieAselectSeq Taselect, typename T>
    decltype(auto) constexpr Get(const T &p) // decltype(auto) keep reference to avoid returned decayed-reference as local to return in calling stack;
    {
        return get<shape_idx::normalize_selection_t<dimension_t<T>, Taselect>>(p);
    }

    //-------------------------------------------------------------------------------------------

    template <t_dimension K, typename T>
    void set(T &p, const value_type_t<T> &v)
    {
        static_assert((shape_idx::prod_v<dimension_t<T>>) > K, "out of linear range");
        traits::access<T, K>::set(p, v);
    }

    template <t_dimension... K, typename T>
        requires(sizeof...(K) > 1)
    void set(T &p, const value_type_t<T> &v)
    {
        static_assert(concepts::PieSelect<shape_idx::select<K...>, dimension_t<T>>, "not valid selection");
        traits::access<T, K...>::set(p, v);
    }

    template <concepts::PieDimensionSeq Tselect, typename T>
    void set(T &p, const value_type_t<T> &v)
    {
        static_assert(Tselect::size() > 1 ? concepts::PieSelect<Tselect, dimension_t<T>> : true, "out of shape range");
        static_assert(Tselect::size() > 1 ? true : ((shape_idx::prod_v<dimension_t<T>>) > shape_idx::front_t<Tselect>::value), "out of linear range");
        traits::access_by_seq<T, Tselect>::set(p, v);
    }

    //-------------------------------------------------------------------------------------------

    template <t_aselect K, typename T>
    void Set(T &p, const value_type_t<T> &v)
    {
        constexpr t_dimension real_K = (K >= 0) ? K : K + shape_idx::prod_v<dimension_t<T>>;
        set<real_K>(p, v);
    }

    template <t_aselect... K, typename T>
        requires(sizeof...(K) > 1)
    void Set(T &p, const value_type_t<T> &v)
    {
        using Taselect = shape_idx::aselect<K...>;
        set<Taselect>(p, v);
    }

    template <concepts::PieAselectSeq IdxSeq, typename T>
    void Set(T &p, const value_type_t<T> &v)
    {
        set<shape_idx::normalize_selection_t<dimension_t<T>, IdxSeq>>(p, v);
    }
} /*end cpie::mpl*/