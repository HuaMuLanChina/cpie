#ifndef CPIE_MPL_TENSOR_VIEWS_SUB_HXX
#define CPIE_MPL_TENSOR_VIEWS_SUB_HXX

#include "mpl/virtual_primary_template.hpp"
#include "mpl/tensor/TENSOR_DECLARE.HXX"
#include "mpl/core/shape.hpp"
#include "mpl/OPERATOR_PIPES.HXX"

namespace cpie::mpl
{
    namespace shape_idx
    {
        namespace details
        {
            template <typename _Tshape, t_dimension... Sel>
            struct exp_sub_result_shapeT;

            template <typename _Tshape, typename _Tsel>
            struct sub_constraintT;
        } // namespace details

        template <typename _Tshape, t_dimension... Sel>
        using exp_sub_result_shape_t = details::exp_sub_result_shapeT<_Tshape, Sel...>::type;
    } // namespace shape_idx

    namespace views
    {
        // TODO need const tensor concept
        template <typename T, typename Sel>
        class sub;

        template <typename T, typename Sel>
        class const_sub;

        template <concepts::PieTensorLike T, t_dimension... Sel>
            requires(shape_idx::details::sub_constraintT<dimension_t<T>, shape_idx::select<Sel...>>::type::value)
        class sub<T, shape_idx::select<Sel...>>;

        template <concepts::PieTensorLike T, t_dimension... Sel>
            requires(shape_idx::details::sub_constraintT<dimension_t<T>, shape_idx::select<Sel...>>::type::value)
        class const_sub<T, shape_idx::select<Sel...>>;

    } // namespace views

    template <typename Sel, concepts::PieTensorLike T>
    _NODISCARD constexpr auto v_sub(T &v);

    template <t_dimension... Sel, concepts::PieTensorLike T>
    _NODISCARD constexpr auto v_sub(T &v);

    template <typename Sel, concepts::PieTensorLike T>
    _NODISCARD constexpr auto x_sub(const T &v);

    template <t_dimension... Sel, concepts::PieTensorLike T>
    _NODISCARD constexpr auto x_sub(const T &v);

    namespace traits
    {
        using views::const_sub;
        using views::sub;

        CPIE_VIEW_TRAITS_DECLARE_KS_T2(sub, T, Sel)
    } // namespace traits

    namespace pipes
    {
        CPIE_MPL_PIPES_DEC_XV_O1_WITH_TARGS(sub,
                                            CPIE_MACRO_ARG(typename Sel), CPIE_MACRO_ARG(Sel),
                                            CPIE_MACRO_ARG(t_dimension... Sel), CPIE_MACRO_ARG(Sel...))
    }

} // namespace cpie::mpl

#endif