#ifndef CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_ACESSE_HPP
#define CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_ACESSE_HPP

#include <cstddef>
#include <utility>
#include "coords_type.hpp"
#include "../mpl_common_defines.hpp"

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
        void set(T &p, const coords_type_t<T> &v)
        {
            return traits::access<T, K...>::set(p, v);
        }

        template <typename IdxSeq, typename T>
        void set(T &p, const coords_type_t<T> &v)
        {
            return traits::access_by_seq<T, IdxSeq>::set(p, v);
        }
    } /*end mpl*/
} /*end cpie*/

#endif