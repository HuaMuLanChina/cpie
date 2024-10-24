#ifndef CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_ARANGE_HXX
#define CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_ARANGE_HXX

#include "mpl/virtual_primary_template.hpp"
#include "mpl/tensor/TENSOR_DECLARE.HXX"
#include "mpl/shape.hpp"

namespace cpie::mpl
{
    namespace views
    {
        template <typename Data_Type, Data_Type _From, Data_Type _To, Data_Type _Step>
        class arange;

        struct make_exp_arange
        {
            template <typename Data_Type, Data_Type _From, Data_Type _To, Data_Type _Step>
            constexpr static auto make_view();
        };
    } // namespace views

    template <typename Data_Type, Data_Type _From, Data_Type _To, Data_Type _Step>
    constexpr auto x_arange();

    template <typename Data_Type, Data_Type _From, Data_Type _To>
    constexpr auto x_arange();

    template <typename Data_Type, Data_Type _To>
    constexpr auto x_arange();

    namespace traits
    {
        using views::arange;
        CPIE_EXP_TRAITS_DECLARE_K(
            CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS4(arange, CPIE_MACRO_TEMPLATE_ARGS1(Data_Type), CPIE_MACRO_TEMPLATE_ARGS1(_From), CPIE_MACRO_TEMPLATE_ARGS1(_To), CPIE_MACRO_TEMPLATE_ARGS1(_Step)),
            CPIE_MACRO_ARG(CPIE_MACRO_TEMPLATE_ARGS_DEC1(Data_Type), CPIE_MACRO_TEMPLATE_NONTYPE_ARGS_DEC1(Data_Type, _From), CPIE_MACRO_TEMPLATE_NONTYPE_ARGS_DEC1(Data_Type, _To), CPIE_MACRO_TEMPLATE_NONTYPE_ARGS_DEC1(Data_Type, _Step)))
    } // namespace traits

} // namespace cpie::mpl

#endif // CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_ARANGE_HXX