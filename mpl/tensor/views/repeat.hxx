#ifndef CPIE_MPL_TENSOR_VIEWS_REPEAT_HXX
#define CPIE_MPL_TENSOR_VIEWS_REPEAT_HXX

#include "mpl/virtual_primary_template.hpp"
#include "mpl/tensor/TENSOR_DECLARE.HXX"
#include "mpl/OPERATOR_PIPES.HXX"

namespace cpie::mpl
{
    namespace views
    {
        template <typename T, typename Repeats, t_normalized_axis _AXIS>
        class repeat_view;

        template <typename T, typename Repeats, t_normalized_axis _AXIS>
        class const_repeat_view;

    } // namespace views

    template <t_normalized_axis A, typename R, concepts::PieTensorLike T>
    _NODISCARD constexpr auto v_repeat(T &v);

    template <t_axis A, typename R, concepts::PieTensorLike T>
    _NODISCARD constexpr auto v_Repeat(T &v);

    template <t_normalized_axis A, size_t... R, concepts::PieTensorLike T>
    _NODISCARD constexpr auto v_repeat(T &v);

    template <t_axis A, size_t... R, concepts::PieTensorLike T>
    _NODISCARD constexpr auto v_Repeat(T &v);

    template <t_normalized_axis A, typename R, concepts::PieTensorLike T>
    _NODISCARD constexpr auto x_repeat(const T &v);

    template <t_axis A, typename R, concepts::PieTensorLike T>
    _NODISCARD constexpr auto x_Repeat(const T &v);

    template <t_normalized_axis A, size_t... R, concepts::PieTensorLike T>
    _NODISCARD constexpr auto x_repeat(const T &v);

    template <t_axis A, size_t... R, concepts::PieTensorLike T>
    _NODISCARD constexpr auto x_Repeat(const T &v);

    namespace traits
    {
        using views::const_repeat_view;
        using views::repeat_view;

        CPIE_VIEW_TRAITS_DECLARE_KS(
            CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS3(repeat_view, CPIE_MACRO_TEMPLATE_ARGS1(T), CPIE_MACRO_TEMPLATE_ARGS1(Repeats), CPIE_MACRO_TEMPLATE_ARGS1(_AXIS)),
            CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CONST_CLS3(repeat_view, CPIE_MACRO_TEMPLATE_ARGS1(T), CPIE_MACRO_TEMPLATE_ARGS1(Repeats), CPIE_MACRO_TEMPLATE_ARGS1(_AXIS)),
            CPIE_MACRO_ARG(CPIE_MACRO_TEMPLATE_ARGS_DEC1(T), CPIE_MACRO_TEMPLATE_ARGS_DEC1(Repeats), CPIE_MACRO_TEMPLATE_NONTYPE_ARGS_DEC1(t_normalized_axis, _AXIS)))

    } // namespace traits

    namespace operators::pipes
    {
        CPIE_MPL_PIPES_DEC_XV_O1_WITH_TARGS(repeat,
                                            CPIE_MACRO_ARG(t_normalized_axis A, typename R), CPIE_MACRO_ARG(A, R),
                                            CPIE_MACRO_ARG(t_normalized_axis A, size_t... R), CPIE_MACRO_ARG(A, R...))

        CPIE_MPL_PIPES_DEC_XV_O1_WITH_TARGS(Repeat,
                                            CPIE_MACRO_ARG(t_axis A, typename R), CPIE_MACRO_ARG(A, R),
                                            CPIE_MACRO_ARG(t_axis A, size_t... R), CPIE_MACRO_ARG(A, R...))
    } // namespace name

}

#endif