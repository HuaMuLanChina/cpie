#ifndef PI_GEOMETRY_MPL_VIRTUAL_PRIMARY_TEMPLATE_VIEWS_HPP
#define PI_GEOMETRY_MPL_VIRTUAL_PRIMARY_TEMPLATE_VIEWS_HPP

#include "mpl_common_defines.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace views
        {
            template <typename _T>
            struct make_slice_view
            {
                template <typename _Tslices>
                constexpr static auto make_view(_T &v)
                {
                }
            };

            template <typename _T>
            struct make_const_slice_view
            {
                template <typename _Tslices>
                constexpr static auto make_view(const _T &v)
                {
                }
            };

            template <typename _T>
            struct make_reshape_view
            {
                template <typename _TShape>
                constexpr static auto make_view(_T &v)
                {
                }
            };

            template <typename _T>
            struct make_const_reshape_view
            {
                template <typename _TShape>
                constexpr static auto make_view(const _T &v)
                {
                }
            };
        } /*end traits*/

        template <typename _Tslices, typename _T>
        constexpr auto slice(_T &v)
        {
            return views::make_slice_view<_T>::make_view<_Tslices>(v);
        }

        template <typename _T, typename _Tslices>
        constexpr auto cslice(const _T &v)
        {
            return views::make_const_slice_view<_T>::make_view<_Tslices>(v);
        }

        template <typename _T, typename _TShape>
        constexpr auto reshape(_T &v)
        {
            return views::make_reshape_view<_T>::make_view<_TShape>(v);
        }

        template <typename _T, typename _TShape>
        constexpr auto creshape(const _T &v)
        {
            return views::make_const_reshape_view<_T>::make_view<_TShape>(v);
        }
    } /*end mpl*/
} /*end cpie*/

#endif