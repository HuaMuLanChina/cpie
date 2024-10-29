#ifndef CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_ACESSE_HPP
#define CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_ACESSE_HPP

#include <cstddef>
#include <utility>
#include "value_type.hpp"
#include "dimension.hpp"
#include "mpl/shape.hpp"
#include "mpl/common_defines.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace traits
        {
            /*
                field access
            */
            template <typename T, t_dimension... K>
            struct access
            {
                PIE_GEOMETRY_MPL_NO_INIT(T)
            };

            template <typename T, typename Seq>
            struct access_by_seq
            {
                PIE_GEOMETRY_MPL_NO_INIT(T)
            };

            template <typename T, t_dimension... K>
            struct access_by_seq<T, std::integer_sequence<t_dimension, K...>> : access<T, K...>
            {
            };

        }

        template <t_dimension... K, typename T>
        // decltype(auto) keep reference to avoid returned decayed-reference as local to return in calling stack;
        decltype(auto) constexpr get(const T &p)
        {
            return traits::access<T, K...>::get(p);
        }

        template <typename IdxSeq, typename T>
        // decltype(auto) keep reference to avoid returned decayed-reference as local to return in calling stack;
        decltype(auto) constexpr get(const T &p)
        {
            return traits::access_by_seq<T, IdxSeq>::get(p);
        }

        template <t_dimension... K, typename T>
        void set(T &p, const value_type_t<T> &v)
        {
            traits::access<T, K...>::set(p, v);
        }

        template <typename IdxSeq, typename T>
        void set(T &p, const value_type_t<T> &v)
        {
            traits::access_by_seq<T, IdxSeq>::set(p, v);
        }

        //-------------------broadcasting shortcut-------------------------

        template <typename Ref, t_dimension... K, typename T>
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

        template <typename Ref, t_dimension... K, typename T>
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
    } /*end mpl*/
} /*end cpie*/

#endif