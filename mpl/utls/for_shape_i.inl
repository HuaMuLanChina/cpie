
#include <cstddef> //size_t
#include <functional>
#include "mpl/core/shape.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace utls
        {
            namespace details
            {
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

            template <concepts::PieShape S, compute_order order, typename F>
            // 设计并行时可以按shape的idx把F展开到并行计算单元
            constexpr inline void for_shape_i(F f)
            {
                details::for_shape_iT<shape_idx::repeat_t<0, S::size()>, shape_idx::to_max_selection_idx<S>, S>::template apply(f);
            }

            template <concepts::PieShape S, concepts::PieSelect<S> From, concepts::PieSelect<S> To, compute_order order, typename F>
            constexpr inline void for_shape_i(F f)
            {
                details::for_shape_iT<From, To, S>::template apply(f);
            }
        } // namespace utls
    } // namespace mpl
} // namespace cpie