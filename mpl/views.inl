#include "mpl/tensor/views.hxx"

namespace cpie
{
    namespace mpl
    {
        namespace views
        {
            template <typename _TslicesList, typename _TensorLike>
            constexpr auto make_slice::make_view(_TensorLike &t)
            {
                return slice_view<_TensorLike, _TslicesList>(t);
            };

            template <typename _TslicesList, typename _TensorLike>
            constexpr auto make_const_slice::make_view(const _TensorLike &v)
            {
                return const_slice_view<_TensorLike, _TslicesList>(v);
            };

            template <typename _TShape, typename _TensorLike>
            constexpr auto make_reshape::make_view(_TensorLike &v)
            {
                return shape_view<_TensorLike, _TShape>(v);
            };

            template <typename _TShape, typename _TensorLike>
            constexpr auto make_const_reshape::make_view(const _TensorLike &v)
            {
                return const_shape_view<_TensorLike, _TShape>(v);
            };

            template <typename F, typename _TensorLike>
            constexpr auto make_exp_transformation::make_view(const _TensorLike &t)
            {
                return transformation<_TensorLike, F>(t);
            };

            template <typename _BinaryOp, typename _TensorLike0, typename _TensorLike1>
            constexpr auto make_exp_binary::make_view(const _TensorLike0 &t0, const _TensorLike1 &t1)
            {
                return binary<_TensorLike0, _TensorLike1, _BinaryOp>(t0, t1);
            }

            template <typename _UnaryOp, typename _TensorLike>
            constexpr auto make_exp_unary::make_view(const _TensorLike &t)
            {
                return unary<_TensorLike, _UnaryOp>(t);
            }
        } /*end views*/

        template <typename _TslicesList, typename _TensorLike>
        constexpr auto slice(_TensorLike &v)
        {
            return views::make_slice::template make_view<_TslicesList>(v);
        }

        template <typename _TslicesList, typename _TensorLike>
        constexpr auto cslice(const _TensorLike &v)
        {
            return views::make_const_slice::template make_view<_TslicesList>(v);
        }

        template <typename _TShape, typename _TensorLike>
        constexpr auto reshape(_TensorLike &v)
        {
            return views::make_reshape::template make_view<_TShape>(v);
        }

        template <typename _TShape, typename _TensorLike>
        constexpr auto creshape(const _TensorLike &v)
        {
            return views::make_const_reshape::template make_view<_TShape>(v);
        }

        template <typename F, typename _TensorLike>
        constexpr auto transform(const _TensorLike &t)
        {
            return views::make_exp_transformation::template make_view<F>(t);
        }

        template <typename _BinaryOp, typename _TensorLike0, typename _TensorLike1>
        constexpr auto bop(const _TensorLike0 &t0, const _TensorLike1 &t1)
        {
            return views::make_exp_binary::template make_view<_BinaryOp>(t0, t1);
        }

        template <typename _UnaryOp, typename _TensorLike>
        constexpr auto uop(const _TensorLike &t)
        {
            return views::make_exp_unary::template make_view<_UnaryOp>(t);
        }
    } /*end mpl*/
} /*end cpie*/