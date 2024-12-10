#ifndef CPIE_MPL_CORE_BROADCASTING_ACCESS_HXX
#define CPIE_MPL_CORE_BROADCASTING_ACCESS_HXX

#include "mpl/virtual_primary_template.hxx"
#include "mpl/core/shape.hxx"

namespace cpie
{
    template <typename Ref, t_dimension K, typename T>
    decltype(auto) constexpr bget(const T &p);

    template <typename Ref, t_dimension... K, typename T>
        requires(dimension_t<Ref>::size() == sizeof...(K)) && (dimension_t<Ref>::size() > 1)
    decltype(auto) constexpr bget(const T &p);

    template <typename Ref, typename Select, typename T>
    decltype(auto) constexpr bget(const T &p);

    template <typename Ref, t_dimension K, typename T>
    void bset(T &p, const value_type_t<T> &v);

    template <typename Ref, t_dimension... K, typename T>
        requires(dimension_t<Ref>::size() == sizeof...(K)) && (dimension_t<Ref>::size() > 1)
    void bset(T &p, const value_type_t<T> &v);

    template <typename Ref, typename Select, typename T>
    void bset(T &p, const value_type_t<T> &v);
} // namespace cpie

#endif