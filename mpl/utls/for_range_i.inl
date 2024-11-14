#include <cstddef> //size_t
#include <functional>
#include "mpl/broadcasting_access.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace utls
        {
            namespace details
            {
                template <size_t Start, size_t End>
                struct for_each_i
                {
                    template <typename F>
                    constexpr static inline void apply(F f)
                    {
                        f(std::integral_constant<size_t, Start>());
                        // std::cout << "start:" << Start << ":";
                        for_each_i<Start + 1, End>::apply(f);
                    }
                };

                template <size_t End>
                struct for_each_i<End, End>
                {
                    template <typename F>
                    constexpr static inline void apply(F f)
                    {
                    }
                };

                template <size_t Start, size_t End>
                struct for_range_ib
                {
                    template <typename _TensorLikeResult, typename _TensorLike0, typename _TensorLike1, typename _BinaryOp>
                    constexpr static inline void apply(_TensorLikeResult &R, const _TensorLike0 &oprand0, const _TensorLike1 &oprand1, _BinaryOp bop)
                    {
                        _set<Start>(R, bop(_get<Start>(oprand0), _get<Start>(oprand1)));
                        for_range_ib<Start + 1, End>::apply(R, oprand0, oprand1, bop);
                    }

                    template <typename _TensorLikeResult, typename _TensorLike0, typename _TensorLike1, typename Tmask, typename _BinaryOp>
                    constexpr static inline void apply(_TensorLikeResult &R, const _TensorLike0 &oprand0, const _TensorLike1 &oprand1, const Tmask &mask, _BinaryOp bop)
                    {
                        if (bget<_TensorLike0, Start>(mask))
                            _set<Start>(R, bop(_get<Start>(oprand0), _get<Start>(oprand1)));
                        for_range_ib<Start + 1, End>::apply(R, oprand0, oprand1, mask, bop);
                    }
                };

                template <size_t End>
                struct for_range_ib<End, End>
                {
                    template <typename _TensorLikeResult, typename _TensorLike0, typename _TensorLike1, typename _BinaryOp>
                    constexpr static inline void apply(_TensorLikeResult &R, const _TensorLike0 &oprand0, const _TensorLike1 &oprand1, _BinaryOp bop)
                    {
                    }

                    template <typename _TensorLikeResult, typename _TensorLike0, typename _TensorLike1, typename Tmask, typename _BinaryOp>
                    constexpr static inline void apply(_TensorLikeResult &R, const _TensorLike0 &oprand0, const _TensorLike1 &oprand1, const Tmask &mask, _BinaryOp bop)
                    {
                    }
                };

                template <size_t Start, size_t End>
                struct for_range_iu
                {
                    template <typename _TensorLikeResult, typename _TensorLike, typename _BinaryOp>
                    constexpr static inline void apply(_TensorLikeResult &R, const _TensorLike &oprand, _BinaryOp bop)
                    {
                        _set<Start>(R, bop(_get<Start>(oprand)));
                        for_range_iu<Start + 1, End>::apply(R, oprand, bop);
                    }

                    template <typename _TensorLikeResult, typename _TensorLike, typename Tmask, typename _BinaryOp>
                    constexpr static inline void apply(_TensorLikeResult &R, const _TensorLike &oprand, const Tmask &mask, _BinaryOp bop)
                    {
                        if (_get<Start>(mask))
                            _set<Start>(R, bop(_get<Start>(oprand)));
                        for_range_iu<Start + 1, End>::apply(R, oprand, mask, bop);
                    }
                };

                template <size_t End>
                struct for_range_iu<End, End>
                {
                    template <typename _TensorLikeResult, typename _TensorLike, typename _BinaryOp>
                    constexpr static inline void apply(_TensorLikeResult &R, const _TensorLike &oprand, _BinaryOp bop)
                    {
                    }

                    template <typename _TensorLikeResult, typename _TensorLike, typename Tmask, typename _BinaryOp>
                    constexpr static inline void apply(_TensorLikeResult &R, const _TensorLike &oprand, const Tmask &mask, _BinaryOp bop)
                    {
                    }
                };

            } // namespace details

            template <size_t S, size_t E, compute_order order, typename F>
            constexpr inline void for_range_i(F f)
            {
                details::for_each_i<S, E>::template apply(f);
            }

            template <size_t I, compute_order order, typename F>
            constexpr inline void for_range_i(F f)
            {
                for_range_i<0, I, order>(f);
            }

            template <size_t S, size_t E, compute_order order, typename _TensorLikeResult, typename _TensorLike0, typename _TensorLike1, typename Tmask, typename _BinaryOp>
            constexpr inline void for_range_ib(_TensorLikeResult &R, const _TensorLike0 &oprand0, const _TensorLike1 &oprand1, const Tmask &mask, _BinaryOp bop)
            {
                if constexpr (std::is_same_v<Tmask, bool>)
                {
                    details::for_range_ib<S, E>::template apply(R, oprand0, oprand1, bop);
                }
                else
                {
                    details::for_range_ib<S, E>::template apply(R, oprand0, oprand1, mask, bop);
                }
            }

            template <size_t S, size_t E, compute_order order, typename _TensorLike0, typename _TensorLike1, typename Tmask, typename _BinaryOp>
            constexpr inline void for_range_ib_inplace(_TensorLike0 &oprand0, const _TensorLike1 &oprand1, const Tmask &mask, _BinaryOp bop)
            {
                for_range_ib<S, E, order>(oprand0, oprand0, oprand1, mask, bop);
            }

            template <size_t I, compute_order order, typename _TensorLikeResult, typename _TensorLike0, typename _TensorLike1, typename Tmask, typename _BinaryOp>
            constexpr inline void for_range_ib(_TensorLikeResult &R, const _TensorLike0 &oprand0, const _TensorLike1 &oprand1, const Tmask &mask, _BinaryOp bop)
            {
                for_range_ib<0, I, order>(R, oprand0, oprand1, mask, bop);
            }

            template <size_t I, compute_order order, typename _TensorLike0, typename _TensorLike1, typename Tmask, typename _BinaryOp>
            constexpr void for_range_ib_inplace(_TensorLike0 &oprand0, const _TensorLike1 &oprand1, const Tmask &mask, _BinaryOp bop)
            {
                for_range_ib<I, order>(oprand0, oprand0, oprand1, mask, bop);
            }

            template <size_t S, size_t E, compute_order order, typename _TensorLikeResult, typename _TensorLike, typename Tmask, typename _UnaryOp>
            constexpr inline void for_range_iu(_TensorLikeResult &R, const _TensorLike &oprand, const Tmask &mask, _UnaryOp uop)
            {
                if constexpr (std::is_same_v<Tmask, bool>)
                {
                    details::for_range_iu<S, E>::template apply(R, oprand, uop);
                }
                else
                {
                    details::for_range_iu<S, E>::template apply(R, oprand, mask, uop);
                }
            }

            template <size_t S, size_t E, compute_order order, typename _TensorLike, typename Tmask, typename _UnaryOp>
            constexpr inline void for_range_iu_inplace(_TensorLike &oprand, const Tmask &mask, _UnaryOp uop)
            {
                for_range_iu<S, E, order, _TensorLike, _TensorLike, Tmask>(oprand, oprand, mask, uop);
            }

            template <size_t I, compute_order order, typename _TensorLikeResult, typename _TensorLike, typename Tmask, typename _UnaryOp>
            constexpr inline void for_range_iu(_TensorLikeResult &R, const _TensorLike &oprand, const Tmask &mask, _UnaryOp uop)
            {
                for_range_iu<0, I, order>(R, oprand, mask, uop);
            }

            template <size_t I, compute_order order, typename _TensorLike, typename Tmask, typename _UnaryOp>
            constexpr inline void for_range_iu_inplace(_TensorLike &oprand, const Tmask &mask, _UnaryOp uop)
            {
                for_range_iu<I, order, _TensorLike, _TensorLike, Tmask>(oprand, oprand, mask, uop);
            }
        } // namespace utls
    } // namespace mpl
} // namespace cpie