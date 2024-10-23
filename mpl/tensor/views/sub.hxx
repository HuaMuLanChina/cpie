#ifndef CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_SUB_HXX
#define CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_SUB_HXX

#include "mpl/virtual_primary_template.hpp"
#include "mpl/tensor/TENSOR_DECLARE.HXX"
#include "mpl/shape.hpp"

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
        template <concepts::PieTensorLike T, t_dimension... Sel>
            requires(shape_idx::details::sub_constraintT<dimension_t<T>, shape_idx::select<Sel...>>::type::value)
        class sub;

        template <concepts::PieTensorLike _TensorLike, t_dimension... Sel>
        class const_sub;

        struct make_exp_sub
        {
            template <typename _TensorLike, t_dimension... Sel>
            constexpr static auto make_view(_TensorLike &t);
        };

        struct make_exp_const_sub
        {
            template <typename _TensorLike, t_dimension... Sel>
            constexpr static auto make_view(const _TensorLike &t);
        };
    } // namespace views

    template <t_dimension... Sel, concepts::PieTensorLike _TensorLike>
    constexpr auto v_sub(_TensorLike &v);

    template <t_dimension... Sel, concepts::PieTensorLike _TensorLike>
    constexpr auto cv_sub(_TensorLike &v);

    namespace traits
    {
        using views::const_sub;
        using views::sub;

        CPIE_VIEW_TRAITS_DECLARE_KS(
            CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS2(sub, CPIE_MACRO_TEMPLATE_ARGS1(_TensorLike), CPIE_MACRO_TEMPLATE_VAR_ARGS1(Sel)),
            CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CONST_CLS2(sub, CPIE_MACRO_TEMPLATE_ARGS1(_TensorLike), CPIE_MACRO_TEMPLATE_VAR_ARGS1(Sel)),
            CPIE_MACRO_ARG(CPIE_MACRO_TEMPLATE_ARGS_DEC1(_TensorLike), CPIE_MACRO_TEMPLATE_VAR_NONTYPE_ARGS_DEC1(t_dimension, Sel)))
    } // namespace traits

} // namespace cpie::mpl

#endif