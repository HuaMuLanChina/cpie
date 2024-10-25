#ifndef CPIE_MPL_TENSOR_VIEWS_CONCATENATE_HXX
#define CPIE_MPL_TENSOR_VIEWS_CONCATENATE_HXX

#include "mpl/shape.hpp"
#include "mpl/virtual_primary_template.hpp"
#include "mpl/tensor/TENSOR_DECLARE.HXX"

namespace cpie::mpl
{
    namespace views
    {
        namespace details
        {
            template <typename _T0, typename _T1, size_t _AXIS>
            struct concatenate_result_shapeT;
        } // namespace details

        template <concepts::PieTensorLike _T0, concepts::PieTensorLike _T1, size_t _AXIS>
            requires(dimension_t<_T0>::size() == dimension_t<_T1>::size() &&
                     shape_idx::equal_v<shape_idx::remove_nth_t<dimension_t<_T0>, _AXIS>, shape_idx::remove_nth_t<dimension_t<_T1>, _AXIS>>)
        using concatenate_result_shape_t = details::concatenate_result_shapeT<_T0, _T1, _AXIS>::type;

        template <concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1, size_t _AXIS>
        class concatenate;

        template <concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1, size_t _AXIS>
        class const_concatenate;

        struct make_concatenate
        {
            template <size_t _AXIS, typename _TensorLike0, typename _TensorLike1>
            constexpr static auto make_view(_TensorLike0 &, _TensorLike1 &);
        };

        struct make_const_concatenate
        {
            template <size_t _AXIS, typename _TensorLike0, typename _TensorLike1>
            constexpr static auto make_view(const _TensorLike0 &, const _TensorLike1 &);
        };
    } // namespace views

    template <size_t _AXIS, concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1>
    constexpr auto v_concat(_TensorLike0 &, _TensorLike1 &);

    template <size_t _AXIS, concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1>
    constexpr auto cv_concat(const _TensorLike0 &, const _TensorLike1 &);

    namespace traits
    {
        using views::concatenate;
        using views::const_concatenate;

        CPIE_VIEW_TRAITS_DECLARE_KS(
            CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS3(concatenate, CPIE_MACRO_TEMPLATE_ARGS1(_TensorLike0), CPIE_MACRO_TEMPLATE_ARGS1(_TensorLike1), CPIE_MACRO_TEMPLATE_ARGS1(_AXIS)),
            CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CONST_CLS3(concatenate, CPIE_MACRO_TEMPLATE_ARGS1(_TensorLike0), CPIE_MACRO_TEMPLATE_ARGS1(_TensorLike1), CPIE_MACRO_TEMPLATE_ARGS1(_AXIS)),
            CPIE_MACRO_ARG(CPIE_MACRO_TEMPLATE_ARGS_DEC1(_TensorLike0), CPIE_MACRO_TEMPLATE_ARGS_DEC1(_TensorLike1), CPIE_MACRO_TEMPLATE_NONTYPE_ARGS_DEC1(size_t, _AXIS)))

    } // namespace traits
} // namespace cpie::mpl

#endif