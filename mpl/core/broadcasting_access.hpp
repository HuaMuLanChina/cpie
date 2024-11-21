#ifndef CPIE_MPL_BROADCASTING_ACCESS_HPP
#define CPIE_MPL_BROADCASTING_ACCESS_HPP

#include "mpl/virtual_primary_template.hpp"
#include "mpl/core/shape.hpp"

namespace cpie::mpl
{
    template <typename Ref, t_dimension K, typename T>
    decltype(auto) constexpr bget(const T &p)
    {
        using ref_shape = dimension_t<Ref>;
        using ref_sel = shape_idx::map_linear_2_select_t<ref_shape, K>;
        using sel = shape_idx::broadcasting_correspondence_t<dimension_t<T>, ref_shape, ref_sel>;
        return get<sel>(p);
    }

    template <typename Ref, t_dimension... K, typename T>
        requires(dimension_t<Ref>::size() == sizeof...(K)) && (dimension_t<Ref>::size() > 1)
    decltype(auto) constexpr bget(const T &p)
    {
        using sel = shape_idx::broadcasting_correspondence_t<dimension_t<T>, dimension_t<Ref>, shape_idx::select<K...>>;
        return get<sel>(p);
    }

    template <typename Ref, typename Select, typename T>
    decltype(auto) constexpr bget(const T &p)
    {
        using sel = shape_idx::broadcasting_correspondence_t<dimension_t<T>, dimension_t<Ref>, Select>;
        return get<sel>(p);
    }

    template <typename Ref, t_dimension K, typename T>
    void bset(T &p, const value_type_t<T> &v)
    {
        using ref_shape = dimension_t<Ref>;
        using ref_sel = shape_idx::map_linear_2_select_t<ref_shape, K>;
        using sel = shape_idx::broadcasting_correspondence_t<dimension_t<T>, ref_shape, ref_sel>;
        set<sel>(p, v);
    }

    template <typename Ref, t_dimension... K, typename T>
        requires(dimension_t<Ref>::size() == sizeof...(K)) && (dimension_t<Ref>::size() > 1)
    void bset(T &p, const value_type_t<T> &v)
    {
        using sel = shape_idx::broadcasting_correspondence_t<dimension_t<T>, dimension_t<Ref>, shape_idx::select<K...>>;
        set<sel>(p, v);
    }

    template <typename Ref, typename Select, typename T>
    void bset(T &p, const value_type_t<T> &v)
    {
        using sel = shape_idx::broadcasting_correspondence_t<dimension_t<T>, dimension_t<Ref>, Select>;
        set<sel>(p, v);
    }
} // namespace cpie::mpl

#endif