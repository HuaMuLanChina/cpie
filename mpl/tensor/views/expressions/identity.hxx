#ifndef CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_IDENTITY_HXX
#define CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_IDENTITY_HXX

#include "mpl/virtual_primary_template.hpp"
#include "mpl/tensor/TENSOR_DECLARE.HXX"

namespace cpie::mpl
{
    namespace views
    {
        namespace details
        {
            template <typename _Tshape>
            struct is_identity;
        } // namespace details

        template <typename Data_Type, concepts::PieShape _Tshape>
            requires(details::is_identity<_Tshape>::value)
        class identity;

        struct make_exp_identity
        {
            template <typename Data_Type, typename _Tshape>
            constexpr static auto make_view();
        };
    } // namespace views

    template <typename Data_Type, t_dimension... Indices>
    constexpr auto x_id();

    namespace traits
    {
        using views::identity;
        CPIE_EXP_TRAITS_DECLARE_KS_T2(identity, Data_Type, _Tshape)
    } // namespace traits

} // namespace cpie::mpl

#endif // CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_IDENTITY_HXX