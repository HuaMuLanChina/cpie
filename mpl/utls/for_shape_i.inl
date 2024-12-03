
#include <cstddef> //size_t
#include <functional>
#include "mpl/core/shape.hpp"
#include "for_range_i.hpp"
namespace cpie::utls
{
    namespace details
    {
        template <typename From, typename To>
        struct for_shape_iv2T
        {
            static const t_dimension Fv = shape_idx::front_v<From>;
            static const t_dimension Tv = shape_idx::front_v<To>;

            using _nFrom = shape_idx::pop_front_t<From>;
            using _nTo = shape_idx::pop_front_t<To>;

            template <t_dimension... I, typename Fn>
            constexpr static inline void apply(Fn &f)
            {
                utls::for_range_i<Fv, Tv>(
                    [&](auto i)
                    {
                        for_shape_iv2T<_nFrom, _nTo>::template apply<I..., i>(f);
                    });
            }
        };

        template <>
        struct for_shape_iv2T<idx_seq::idx_sequence<t_dimension>, idx_seq::idx_sequence<t_dimension>>
        {
            template <t_dimension... I, typename Fn>
            static constexpr inline void apply(Fn &f)
            {
                f(std::integral_constant<t_dimension, I>()...);
            }
        };

        template <typename _From, typename _To, typename _TShape>
        struct for_shape_iT
        {
        };

        template <t_dimension... _Tindices, typename _To, typename _TShape>
        struct for_shape_iT<shape_idx::select<_Tindices...>, _To, _TShape>
        {
            template <typename F>
            constexpr static inline void apply(F f)
            {
                f(std::integral_constant<size_t, _Tindices>()...);
                for_shape_iT<shape_idx::inc_t<_TShape, shape_idx::select<_Tindices...>>, _To, _TShape>::apply(f);
            }
        };

        template <t_dimension... _Tindices, typename _TShape>
        struct for_shape_iT<shape_idx::select<_Tindices...>, shape_idx::select<_Tindices...>, _TShape>
        {
            template <typename F>
            constexpr static inline void apply(F f)
            {
                f(std::integral_constant<size_t, _Tindices>()...);
            }
        };

    } // namespace details

    // 设计并行时可以按shape的idx把F展开到并行计算单元
    template <concepts::PieShape S, compute_order order, typename F>
    constexpr inline void for_shape_i(F f)
    {
        details::for_shape_iv2T<shape_idx::repeat_t<0, S::size()>, S>::template apply(f);
    }

    template <typename From, typename To, compute_order order, typename F>
    constexpr inline void for_shape_i(F f)
    {
        details::for_shape_iv2T<From, To>::template apply(f);
    }
} // namespace cpie::utls