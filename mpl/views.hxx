#ifndef CPIE_MPL_VIEWS_HXX
#define CPIE_MPL_VIEWS_HXX

#include "mpl/mpl_common_defines.hpp"
#include "mpl/type_list.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace views
        {
            struct make_slice
            {
                template <typename _TslicesList, typename _TensorLike>
                constexpr static auto make_view(_TensorLike &t);
            };

            struct make_const_slice
            {
                template <typename _TslicesList, typename _TensorLike>
                constexpr static auto make_view(const _TensorLike &t);
            };

            struct make_reshape
            {
                template <typename _TShape, typename _TensorLike>
                constexpr static auto make_view(_TensorLike &v);
            };

            struct make_const_reshape
            {
                template <typename _TShape, typename _TensorLike>
                constexpr static auto make_view(const _TensorLike &v);
            };

            struct make_exp_transformation
            {
                template <typename F, typename _TensorLike>
                constexpr static auto make_view(const _TensorLike &t);
            };

            struct make_exp_binary
            {
                template <typename _BinaryOp, typename _TensorLike0, typename _TensorLike1>
                constexpr static auto make_view(const _TensorLike0 &t0, const _TensorLike1 &t1);
            };

            struct make_exp_unary
            {
                template <typename _UnaryOp, typename _TensorLike>
                constexpr static auto make_view(const _TensorLike &t);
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

        template <typename F, typename _TensorLike>
        constexpr auto transform(const _TensorLike &t);

        template <typename _BinaryOp, typename _TensorLike0, typename _TensorLike1>
        constexpr auto bop(const _TensorLike0 &t0, const _TensorLike1 &t1);

        template <typename _UnaryOp, typename _TensorLike>
        constexpr auto uop(const _TensorLike &t);
    } /*end mpl*/
} /*end cpie*/

#endif