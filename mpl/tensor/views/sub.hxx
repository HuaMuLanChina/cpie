#ifndef CPIE_MPL_TENSOR_VIEWS_SUB_HXX
#define CPIE_MPL_TENSOR_VIEWS_SUB_HXX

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

        struct make_sub
        {
            template <typename T, typename Sel>
            constexpr static auto make_view(T &t);
        };

        struct make_const_sub
        {
            template <typename T, typename Sel>
            constexpr static auto make_view(const T &t);
        };
    } // namespace views

    template <t_dimension... Sel, concepts::PieTensorLike T>
    constexpr auto v_sub(T &v);

    template <typename Sel, concepts::PieTensorLike T>
    constexpr auto v_sub(T &v);

    template <t_dimension... Sel, concepts::PieTensorLike T>
    constexpr auto cv_sub(const T &v);

    template <typename Sel, concepts::PieTensorLike T>
    constexpr auto cv_sub(const T &v);

    namespace traits
    {
        using views::const_sub;
        using views::sub;

        CPIE_VIEW_TRAITS_DECLARE_KS_T2(sub, T, Sel)
        // CPIE_VIEW_TRAITS_DECLARE_KS(
        //     CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS2(sub, CPIE_MACRO_TEMPLATE_ARGS1(T), CPIE_MACRO_TEMPLATE_VAR_ARGS1(Sel)),
        //     CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CONST_CLS2(sub, CPIE_MACRO_TEMPLATE_ARGS1(T), CPIE_MACRO_TEMPLATE_VAR_ARGS1(Sel)),
        //     CPIE_MACRO_ARG(CPIE_MACRO_TEMPLATE_ARGS_DEC1(T), CPIE_MACRO_TEMPLATE_VAR_NONTYPE_ARGS_DEC1(t_dimension, Sel)))
    } // namespace traits

} // namespace cpie::mpl

#endif