#ifndef CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_ASTYPE_HXX
#define CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_ASTYPE_HXX

#include "mpl/virtual_primary_template.hpp"
#include "mpl/tensor/TENSOR_DECLARE.HXX"
#include "mpl/core/shape.hpp"

namespace cpie
{
    namespace views
    {
        template <concepts::PieTensorLike T, typename AsType>
            requires(std::is_constructible_v<value_type_t<T>, AsType>)
        class astype;
    } // namespace views

    template <typename AsType, typename T>
    _NODISCARD constexpr auto x_astype(T &&v);

    namespace traits
    {
        using views::astype;
        CPIE_EXP_TRAITS_DECLARE_KS_T2(astype, T, AsType)
    } // namespace traits

    namespace operators::pipes
    {
        CPIE_MPL_PIPES_DEC_WITH_TARGS(x_astype, typename AsType, AsType)
    } // namespace operators::pipes
} // namespace cpie

#endif
