#ifndef CPIE_MPL_UTLS_FOR_RANGE_I_HXX
#define CPIE_MPL_UTLS_FOR_RANGE_I_HXX

#include <cstddef> //size_t

namespace cpie
{
    namespace mpl
    {
        namespace utls
        {
            /*!
            \brief iter over [0,I)
            \details for i in range[0,I)
            \tparam I iterator
            \tparam F callback F::(size_t i)->void
            */
            template <size_t I, typename F>
            constexpr void for_range_i(F f);

            /*!
            \brief iter over [S,E)
            \details for i in range[S,E)
            \tparam S iterator start
            \tparam E iterator end
            \tparam F callback F::(size_t i)->void
            */
            template <size_t S, size_t E, typename F>
            constexpr void for_range_i(F f);

            /*!
            \brief iter over [0,I)
            \details for i in range[0,I)
            \tparam I iterator
            \tparam _BinaryOp callback _BinaryOp::(_TensorLike0 oprand0, _TensorLike1 oprand1)->_TensorLikeResult
            \tparam _TensorLikeResult result
            \tparam _TensorLike0 oprand0 for _BinaryOp
            \tparam _TensorLike1 oprand1 for _BinaryOp
            \tparam Tmask mask
            */
            template <size_t I, typename _BinaryOp, typename _TensorLikeResult, typename _TensorLike0, typename _TensorLike1, typename Tmask>
            constexpr void for_range_ib(_TensorLikeResult &R, const _TensorLike0 &oprand0, const _TensorLike1 &oprand1, const Tmask &mask);

            /*!
            \brief iter over [S,E)
            \details for i in range[S,E)
            \tparam S range start
            \tparam E range end
            \tparam _BinaryOp callback _BinaryOp::(_TensorLike0 oprand0, _TensorLike1 oprand1)->_TensorLikeResult
            \tparam _TensorLikeResult result
            \tparam _TensorLike0 oprand0 for _BinaryOp
            \tparam _TensorLike1 oprand1 for _BinaryOp
            \tparam Tmask mask
            */
            template <size_t S, size_t E, typename _BinaryOp, typename _TensorLikeResult, typename _TensorLike0, typename _TensorLike1, typename Tmask>
            constexpr inline void for_range_ib(_TensorLikeResult &R, const _TensorLike0 &oprand0, const _TensorLike1 &oprand1, const Tmask &mask);

            template <size_t S, size_t E, typename _BinaryOp, typename _TensorLikeResult, typename _TensorLike, typename Tmask>
            constexpr inline void for_range_iu(_TensorLikeResult &R, const _TensorLike &oprand, const Tmask &mask);
        } // namespace utls
    } // namespace mpl
} // namespace cpie

#endif // CPIE_MPL_UTLS_FOR_RANGE_I_HXX