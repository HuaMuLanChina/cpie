#include "mpl/core/shape.hpp"
#include "mpl/utls/for_shape_i.hpp"

namespace cpie::mpl
{
    namespace utls
    {

        namespace details
        {
            template <typename _Tselect0, typename _Tselect1>
            struct _apply_select_idx;

            template <t_dimension... Isels0, t_dimension... Isels1>
            struct _apply_select_idx<shape_idx::select<Isels0...>, shape_idx::select<Isels1...>>
            {
                template <typename F>
                static constexpr void apply(F f)
                {
                    f(std::integral_constant<t_dimension, Isels0>()...)(std::integral_constant<t_dimension, Isels1>()...);
                }
            };

            template <typename _Tshape0, typename _Tshape1>
            struct _for_broadcasting_iT
            {
                using broad_casting_shape = shape_idx::broadcasting_shape_t<_Tshape0, _Tshape1>;
                template <typename F>
                static constexpr void apply(F f)
                {
                    for_shape_i<broad_casting_shape>(
                        [&](auto... i)
                        {
                            using b_sel = shape_idx::select<i...>;
                            using sel0 = shape_idx::map_back_broadcasting_select_t<broad_casting_shape, b_sel, _Tshape0>;
                            using sel1 = shape_idx::map_back_broadcasting_select_t<broad_casting_shape, b_sel, _Tshape1>;
                            _apply_select_idx<sel0, sel1>::apply(f);
                        });
                }
            };

        } // namespace details

        template <typename _Tshape0, typename _Tshape1, compute_order order, typename F>
            requires(shape_idx::is_shape_broadcasting_v<_Tshape0, _Tshape1>)
        constexpr void for_broadcasting_i(F f)
        {
            details::_for_broadcasting_iT<_Tshape0, _Tshape1>::apply(f);
        }
    } // namespace utls
}