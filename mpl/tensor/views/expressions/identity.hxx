#ifndef CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_IDENTITY_HXX
#define CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_IDENTITY_HXX

#include "mpl/virtual_primary_template.hpp"
#include "mpl/tensor/TENSOR_DECLARE.HXX"

namespace cpie::mpl
{
    namespace views
    {
        template <typename Data_Type, concepts::PieShape _Tshape, int Offset>
        class identity;

        struct make_exp_identity
        {
            template <typename Data_Type, typename _Tshape, int Offset>
            constexpr static auto make_view();
        };
    } // namespace views

    template <typename Data_Type, t_dimension... Indices>
    constexpr auto x_identity();

    template <typename Data_Type, typename _Tshape, int Offset>
    constexpr auto x_identity();

    namespace traits
    {
        using views::identity;
        CPIE_EXP_TRAITS_DECLARE_KS(
            CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS3(identity, CPIE_MACRO_TEMPLATE_ARGS1(Data_Type), CPIE_MACRO_TEMPLATE_ARGS1(_Tshape), CPIE_MACRO_TEMPLATE_ARGS1(Offset)),
            CPIE_MACRO_ARG(CPIE_MACRO_TEMPLATE_ARGS_DEC1(Data_Type), CPIE_MACRO_TEMPLATE_ARGS_DEC1(_Tshape), CPIE_MACRO_TEMPLATE_NONTYPE_ARGS_DEC1(int, Offset)))
    } // namespace traits

} // namespace cpie::mpl

#endif // CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_IDENTITY_HXX