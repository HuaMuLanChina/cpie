#ifndef CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_IDENTITY_HXX
#define CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_IDENTITY_HXX

#include "mpl/virtual_primary_template.hpp"
#include "mpl/tensor/TENSOR_DECLARE.HXX"

namespace cpie::mpl
{
    namespace views
    {
        template <typename Data_Type, t_dimension D, t_dimension Rank>
        class identity;

        struct make_exp_identity
        {
            template <typename Data_Type, t_dimension D, t_dimension Rank>
            constexpr static auto make_view();
        };
    } // namespace views

    template <typename Data_Type, t_dimension D, t_dimension Rank>
    constexpr auto x_id();

    namespace traits
    {
        using views::identity;
        CPIE_EXP_TRAITS_DECLARE_KS(
            CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS3(identity, CPIE_MACRO_TEMPLATE_ARGS1(Data_Type), CPIE_MACRO_TEMPLATE_ARGS1(D), CPIE_MACRO_TEMPLATE_ARGS1(Rank)),
            CPIE_MACRO_ARG(CPIE_MACRO_TEMPLATE_ARGS_DEC1(Data_Type), CPIE_MACRO_TEMPLATE_NONTYPE_ARGS_DEC1(t_dimension, D), CPIE_MACRO_TEMPLATE_NONTYPE_ARGS_DEC1(t_dimension, Rank)))
    } // namespace traits

} // namespace cpie::mpl

#endif // CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_IDENTITY_HXX