#ifndef CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_ACC_HXX
#define CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_ACC_HXX

#include "mpl/virtual_primary_template.hxx"
#include "mpl/tensor/TENSOR_DECLARE.HXX"
#include "mpl/OPERATOR_PIPES.HXX"

namespace cpie
{
    namespace views
    {
        template <concepts::PieTensorLike T, typename BinaryOp, t_normalized_axis N_AXIS, bool keepdims>
        class acc;

    } // namespace views

    template <t_normalized_axis N_AXIS, bool keepdims = false, typename T, typename BinaryOp>
    _NODISCARD constexpr auto x_acc(T &&v, BinaryOp bop);

    template <t_axis AXIS, bool keepdims = false, typename T, typename BinaryOp>
    _NODISCARD constexpr auto x_Acc(T &&v, BinaryOp bop);

    template <t_normalized_axis N_AXIS, template <typename> class TBinary, bool keepdims = false, typename T>
    _NODISCARD constexpr auto x_acc(T &&v);

    template <t_axis AXIS, template <typename> class TBinary, bool keepdims = false, typename T>
    _NODISCARD constexpr auto x_Acc(T &&v);

    namespace traits
    {
        using views::acc;
        CPIE_EXP_TRAITS_DECLARE_KS(
            CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS4(acc, CPIE_MACRO_TEMPLATE_ARGS1(T), CPIE_MACRO_TEMPLATE_ARGS1(BinaryOp), CPIE_MACRO_TEMPLATE_ARGS1(N_AXIS), CPIE_MACRO_TEMPLATE_ARGS1(keepdims)),
            CPIE_MACRO_ARG(CPIE_MACRO_TEMPLATE_ARGS_DEC1(T), CPIE_MACRO_TEMPLATE_ARGS_DEC1(BinaryOp), CPIE_MACRO_TEMPLATE_NONTYPE_ARGS_DEC1(t_normalized_axis, N_AXIS), CPIE_MACRO_TEMPLATE_NONTYPE_ARGS_DEC1(bool, keepdims)))
    } // namespace traits

    namespace operators::pipes
    {
        CPIE_MPL_PIPES_DEC_WITH_TARGS(x_acc,
                                      CPIE_MACRO_ARG(t_normalized_axis N_AXIS, template <typename> class TBinary, bool keepdims = false),
                                      CPIE_MACRO_ARG(N_AXIS, TBinary, keepdims))

        CPIE_MPL_PIPES_DEC_WITH_TARGS_FN(x_acc,
                                         CPIE_MACRO_ARG(t_normalized_axis N_AXIS, bool keepdims = false),
                                         CPIE_MACRO_ARG(N_AXIS, keepdims),
                                         CPIE_MACRO_ARG(typename BinaryOp),
                                         BinaryOp)

        CPIE_MPL_PIPES_DEC_WITH_TARGS(x_Acc,
                                      CPIE_MACRO_ARG(t_axis AXIS, template <typename> class TBinary, bool keepdims = false),
                                      CPIE_MACRO_ARG(AXIS, TBinary, keepdims))

        CPIE_MPL_PIPES_DEC_WITH_TARGS_FN(x_Acc,
                                         CPIE_MACRO_ARG(t_axis AXIS, bool keepdims = false),
                                         CPIE_MACRO_ARG(AXIS, keepdims),
                                         CPIE_MACRO_ARG(typename BinaryOp),
                                         BinaryOp)
    } // namespace operators::pipes

} // namespace cpie

#endif // CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_ACC_HXX