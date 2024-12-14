#ifndef CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_BROADCAST_TO_HXX
#define CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_BROADCAST_TO_HXX

#include "mpl/virtual_primary_template.hxx"
#include "mpl/tensor/TENSOR_DECLARE.HXX"
#include "mpl/OPERATOR_PIPES.HXX"

namespace cpie
{
    namespace views
    {
        template <concepts::PieTensorLike T, typename Shape>
        class broadcast_to;

    } // namespace views

    template <typename Shape, typename T>
    _NODISCARD constexpr auto x_broadcast_to(T &&t);

    namespace traits
    {
        using views::broadcast_to;
        CPIE_EXP_TRAITS_DECLARE_KS_T2(broadcast_to, T, Shape)
    } // namespace traits

    namespace operators::pipes
    {
        CPIE_MPL_PIPES_DEC_WITH_TARGS(x_broadcast_to, CPIE_MACRO_ARG(typename Shape), Shape)
    } // namespace operators::pipes

} // namespace cpie

#endif