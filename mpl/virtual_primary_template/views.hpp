#ifndef PI_GEOMETRY_MPL_VIRTUAL_PRIMARY_TEMPLATE_VIEWS_HPP
#define PI_GEOMETRY_MPL_VIRTUAL_PRIMARY_TEMPLATE_VIEWS_HPP

#include "mpl_common_defines.hpp"
#include "type_list.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace views
        {
            template <typename _T>
            struct make_slice_view
            {
                template <typename _TslicesList>
                constexpr static auto make_view(_T &v);
            };

            template <typename _T>
            struct make_const_slice_view
            {
                template <typename _TslicesList>
                constexpr static auto make_view(const _T &v);
            };

            template <typename _T>
            struct make_reshape_view
            {
                template <typename _TslicesList>
                constexpr static auto make_view(_T &v);
            };

            template <typename _T>
            struct make_const_reshape_view
            {
                template <typename _TslicesList>
                constexpr static auto make_view(const _T &v);
            };
        } /*end views*/

        template <typename _TslicesList, typename _T>
        constexpr auto slice(_T &v);

        template <typename _TslicesList, typename _T>
        constexpr auto cslice(const _T &v);

        template <typename _TShape, typename _T>
        constexpr auto reshape(_T &v);

        template <typename _TShape, typename _T>
        constexpr auto creshape(const _T &v);
    } /*end mpl*/
} /*end cpie*/

#include "views.inl"

#endif