#include <cstddef> //size_t
#include <functional>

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

                template <size_t Start, size_t End, typename _BinaryOp>
                struct for_range_ib
                {
                    template <typename _TensorLikeResult, typename _TensorLike0, typename _TensorLike1>
                    constexpr static inline void apply(_TensorLikeResult &R, const _TensorLike0 &oprand0, const _TensorLike1 &oprand1)
                    {
                        set<Start>(R, _BinaryOp{}(get<Start>(oprand0), get<Start>(oprand1)));
                        for_range_ib<Start + 1, End, _BinaryOp>::apply(R, oprand0, oprand1);
                    }

                    template <typename _TensorLikeResult, typename _TensorLike0, typename _TensorLike1, typename Tmask>
                    constexpr static inline void apply(_TensorLikeResult &R, const _TensorLike0 &oprand0, const _TensorLike1 &oprand1, const Tmask &mask)
                    {
                        if (get<Start>(mask))
                            set<Start>(R, _BinaryOp{}(get<Start>(oprand0), get<Start>(oprand1)));
                        for_range_ib<Start + 1, End, _BinaryOp>::apply(R, oprand0, oprand1, mask);
                    }
                };

                template <size_t End, typename _BinaryOp>
                struct for_range_ib<End, End, _BinaryOp>
                {
                    template <typename _TensorLikeResult, typename _TensorLike0, typename _TensorLike1>
                    constexpr static inline void apply(_TensorLikeResult &R, const _TensorLike0 &oprand0, const _TensorLike1 &oprand1)
                    {
                    }

                    template <typename _TensorLikeResult, typename _TensorLike0, typename _TensorLike1, typename Tmask>
                    constexpr static inline void apply(_TensorLikeResult &R, const _TensorLike0 &oprand0, const _TensorLike1 &oprand1, const Tmask &mask)
                    {
                    }
                };

                template <size_t Start, size_t End, typename _BinaryOp>
                struct for_range_iu
                {
                    template <typename _TensorLikeResult, typename _TensorLike>
                    constexpr static inline void apply(_TensorLikeResult &R, const _TensorLike &oprand)
                    {
                        set<Start>(R, _BinaryOp{}(get<Start>(oprand)));
                        for_range_iu<Start + 1, End, _BinaryOp>::apply(R, oprand);
                    }

                    template <typename _TensorLikeResult, typename _TensorLike, typename Tmask>
                    constexpr static inline void apply(_TensorLikeResult &R, const _TensorLike &oprand, const Tmask &mask)
                    {
                        if (get<Start>(mask))
                            set<Start>(R, _BinaryOp{}(get<Start>(oprand)));
                        for_range_iu<Start + 1, End, _BinaryOp>::apply(R, oprand, mask);
                    }
                };

                template <size_t End, typename _BinaryOp>
                struct for_range_iu<End, End, _BinaryOp>
                {
                    template <typename _TensorLikeResult, typename _TensorLike>
                    constexpr static inline void apply(_TensorLikeResult &R, const _TensorLike &oprand)
                    {
                    }

                    template <typename _TensorLikeResult, typename _TensorLike, typename Tmask>
                    constexpr static inline void apply(_TensorLikeResult &R, const _TensorLike &oprand, const Tmask &mask)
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

            template <size_t S, size_t E, typename _BinaryOp, compute_order order, typename _TensorLikeResult, typename _TensorLike0, typename _TensorLike1, typename Tmask>
            constexpr inline void for_range_ib(_TensorLikeResult &R, const _TensorLike0 &oprand0, const _TensorLike1 &oprand1, const Tmask &mask)
            {
                if constexpr (std::is_same_v<Tmask, bool>)
                {
                    details::for_range_ib<S, E, _BinaryOp>::template apply(R, oprand0, oprand1);
                }
                else
                {
                    details::for_range_ib<S, E, _BinaryOp>::template apply(R, oprand0, oprand1, mask);
                }
            }

            template <size_t S, size_t E, typename _BinaryOp, compute_order order, typename _TensorLike0, typename _TensorLike1, typename Tmask>
            constexpr inline void for_range_ib_inplace(_TensorLike0 &oprand0, const _TensorLike1 &oprand1, const Tmask &mask)
            {
                for_range_ib<S, E, _BinaryOp, order, _TensorLike0, _TensorLike0, _TensorLike1, Tmask>(oprand0, oprand0, oprand1, mask);
            }

            template <size_t I, typename _BinaryOp, compute_order order, typename _TensorLikeResult, typename _TensorLike0, typename _TensorLike1, typename Tmask>
            constexpr inline void for_range_ib(_TensorLikeResult &R, const _TensorLike0 &oprand0, const _TensorLike1 &oprand1, const Tmask &mask)
            {
                for_range_ib<0, I, _BinaryOp, order>(R, oprand0, oprand1, mask);
            }

            template <size_t I, typename _BinaryOp, compute_order order, typename _TensorLike0, typename _TensorLike1, typename Tmask>
            constexpr void for_range_ib_inplace(_TensorLike0 &oprand0, const _TensorLike1 &oprand1, const Tmask &mask)
            {
                for_range_ib<I, _BinaryOp, order, _TensorLike0, _TensorLike0, _TensorLike1, Tmask>(oprand0, oprand0, oprand1, mask);
            }

            template <size_t S, size_t E, typename _UnaryOp, compute_order order, typename _TensorLikeResult, typename _TensorLike, typename Tmask>
            constexpr inline void for_range_iu(_TensorLikeResult &R, const _TensorLike &oprand, const Tmask &mask)
            {
                if constexpr (std::is_same_v<Tmask, bool>)
                {
                    details::for_range_iu<S, E, _UnaryOp>::template apply(R, oprand);
                }
                else
                {
                    details::for_range_iu<S, E, _UnaryOp>::template apply(R, oprand, mask);
                }
            }

            template <size_t S, size_t E, typename _UnaryOp, compute_order order, typename _TensorLike, typename Tmask>
            constexpr inline void for_range_iu_inplace(_TensorLike &oprand, const Tmask &mask)
            {
                for_range_iu<S, E, _UnaryOp, order, _TensorLike, _TensorLike, Tmask>(oprand, oprand, mask);
            }

            template <size_t I, typename _UnaryOp, compute_order order, typename _TensorLikeResult, typename _TensorLike, typename Tmask>
            constexpr inline void for_range_iu(_TensorLikeResult &R, const _TensorLike &oprand, const Tmask &mask)
            {
                for_range_iu<0, I, _UnaryOp, order>(R, oprand, mask);
            }

            template <size_t I, typename _UnaryOp, compute_order order, typename _TensorLike, typename Tmask>
            constexpr inline void for_range_iu_inplace(_TensorLike &oprand, const Tmask &mask)
            {
                for_range_iu<I, _UnaryOp, order, _TensorLike, _TensorLike, Tmask>(oprand, oprand, mask);
            }
        } // namespace utls
    } // namespace mpl
} // namespace cpie