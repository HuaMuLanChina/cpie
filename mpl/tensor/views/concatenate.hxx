#ifndef CPIE_MPL_TENSOR_VIEWS_CONCATENATE_HXX
#define CPIE_MPL_TENSOR_VIEWS_CONCATENATE_HXX

#include "mpl/core/shape.hpp"
#include "mpl/virtual_primary_template.hpp"
#include "mpl/tensor/TENSOR_DECLARE.HXX"
#include "mpl/OPERATOR_PIPES.HXX"

namespace cpie::mpl
{
    namespace views
    {
        namespace details
        {
            template <typename _T0, typename _T1, t_normalized_axis _AXIS>
            struct concatenate_result_shapeT;
        } // namespace details

        template <concepts::PieTensorLike _T0, concepts::PieTensorLike _T1, t_axis _AXIS>
            requires(dimension_t<_T0>::size() == dimension_t<_T1>::size() &&
                     shape_idx::equal_v<shape_idx::remove_nth_t<dimension_t<_T0>, shape_idx::axis_v<dimension_t<_T0>, _AXIS>>, shape_idx::remove_nth_t<dimension_t<_T1>, shape_idx::axis_v<dimension_t<_T0>, _AXIS>>>)
        using concatenate_result_shape_t = details::concatenate_result_shapeT<_T0, _T1, shape_idx::axis_v<dimension_t<_T0>, _AXIS>>::type;

        template <concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1, t_normalized_axis _AXIS>
        class concatenate;

        template <concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1, t_normalized_axis _AXIS>
        class const_concatenate;

    } // namespace views

    template <t_normalized_axis _AXIS, concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1>
    _NODISCARD constexpr auto v_concat(_TensorLike0 &, _TensorLike1 &);

    template <t_normalized_axis _AXIS, concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1>
    _NODISCARD constexpr auto x_concat(const _TensorLike0 &, const _TensorLike1 &);

    template <t_axis _AXIS, concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1>
    _NODISCARD constexpr auto v_Concat(_TensorLike0 &, _TensorLike1 &);

    template <t_axis _AXIS, concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1>
    _NODISCARD constexpr auto x_Concat(const _TensorLike0 &, const _TensorLike1 &);

    namespace traits
    {
        using views::concatenate;
        using views::const_concatenate;

        CPIE_VIEW_TRAITS_DECLARE_KS(
            CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS3(concatenate, CPIE_MACRO_TEMPLATE_ARGS1(_TensorLike0), CPIE_MACRO_TEMPLATE_ARGS1(_TensorLike1), CPIE_MACRO_TEMPLATE_ARGS1(_AXIS)),
            CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CONST_CLS3(concatenate, CPIE_MACRO_TEMPLATE_ARGS1(_TensorLike0), CPIE_MACRO_TEMPLATE_ARGS1(_TensorLike1), CPIE_MACRO_TEMPLATE_ARGS1(_AXIS)),
            CPIE_MACRO_ARG(CPIE_MACRO_TEMPLATE_ARGS_DEC1(_TensorLike0), CPIE_MACRO_TEMPLATE_ARGS_DEC1(_TensorLike1), CPIE_MACRO_TEMPLATE_NONTYPE_ARGS_DEC1(size_t, _AXIS)))

    } // namespace traits

    namespace operators::pipes
    {
        namespace details
        {
            template <t_normalized_axis _AXIS, concepts::PieTensorLike _TensorLike1>
            struct dummpy_v_concatT;

            template <t_normalized_axis _AXIS, concepts::PieTensorLike _TensorLike1>
            struct dummpy_x_concatT;

            template <t_axis _AXIS, concepts::PieTensorLike _TensorLike1>
            struct dummpy_v_ConcatT;

            template <t_axis _AXIS, concepts::PieTensorLike _TensorLike1>
            struct dummpy_x_ConcatT;
        } // namespace details

        template <t_normalized_axis _AXIS, concepts::PieTensorLike _TensorLike1>
        _NODISCARD constexpr auto v_concat(_TensorLike1 &);

        template <t_normalized_axis _AXIS, concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1>
        constexpr auto operator|(_TensorLike0 &, details::dummpy_v_concatT<_AXIS, _TensorLike1> dummy);

        template <t_normalized_axis _AXIS, concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1>
        constexpr auto operator|(_TensorLike0 &&, details::dummpy_v_concatT<_AXIS, _TensorLike1> dummy) = delete;

        template <t_normalized_axis _AXIS, concepts::PieTensorLike _TensorLike1>
        _NODISCARD constexpr auto x_concat(const _TensorLike1 &);

        template <t_normalized_axis _AXIS, concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1>
        _NODISCARD constexpr auto operator|(const _TensorLike0 &, details::dummpy_x_concatT<_AXIS, _TensorLike1> dummy);

        template <t_normalized_axis _AXIS, concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1>
        constexpr auto operator|(_TensorLike0 &&, details::dummpy_x_concatT<_AXIS, _TensorLike1> dummy) = delete;

        template <t_axis _AXIS, concepts::PieTensorLike _TensorLike1>
        _NODISCARD constexpr auto v_Concat(_TensorLike1 &);

        template <t_axis _AXIS, concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1>
        _NODISCARD constexpr auto operator|(_TensorLike0 &, details::dummpy_v_ConcatT<_AXIS, _TensorLike1> dummy);

        template <t_axis _AXIS, concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1>
        constexpr auto operator|(_TensorLike0 &&, details::dummpy_v_ConcatT<_AXIS, _TensorLike1> dummy) = delete;

        template <t_axis _AXIS, concepts::PieTensorLike _TensorLike1>
        _NODISCARD constexpr auto x_Concat(const _TensorLike1 &);

        template <t_axis _AXIS, concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1>
        _NODISCARD constexpr auto operator|(const _TensorLike0 &, details::dummpy_x_ConcatT<_AXIS, _TensorLike1> dummy);

        template <t_axis _AXIS, concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1>
        constexpr auto operator|(_TensorLike0 &&, details::dummpy_x_ConcatT<_AXIS, _TensorLike1> dummy) = delete;
    } // namespace operators::pipes

} // namespace cpie::mpl

#endif