#include "mpl/tensor/views/slice_view.hpp"
#include "mpl/tensor/views/shape_view.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace views
        {
            template <typename _T>
            template <typename _TslicesList>
            constexpr auto make_slice_view<_T>::make_view(_T &v)
            {
                return slice_view<_T, _TslicesList>(v);
            };

            template <typename _T>
            template <typename _TslicesList>
            constexpr auto make_const_slice_view<_T>::make_view(const _T &v)
            {
                return const_slice_view<_T, _TslicesList>(v);
            };

            template <typename _T>
            template <typename _TShape>
            constexpr auto make_reshape_view<_T>::make_view(_T &v) {
                return shape_view<_T, _TShape>(v);
            };

            template <typename _T>
            template <typename _TShape>
            constexpr auto make_const_reshape_view<_T>::make_view(const _T &v) {
                return const_shape_view<_T, _TShape>(v);
            };
        } /*end views*/

        template <typename _TslicesList, typename _T>
        constexpr auto slice(_T &v)
        {
            return views::make_slice_view<_T>::template make_view<_TslicesList>(v);
        }

        template <typename _TslicesList, typename _T>
        constexpr auto cslice(const _T &v)
        {
            return views::make_const_slice_view<_T>::template make_view<_TslicesList>(v);
        }

        template <typename _TShape, typename _T>
        constexpr auto reshape(_T &v)
        {
            return views::make_reshape_view<_T>::template make_view<_TShape>(v);
        }

        template <typename _TShape, typename _T>
        constexpr auto creshape(const _T &v)
        {
            return views::make_const_reshape_view<_T>::template make_view<_TShape>(v);
        }
    } /*end mpl*/
} /*end cpie*/