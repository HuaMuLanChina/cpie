#ifndef CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_EXPRESSION_HXX
#define CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_EXPRESSION_HXX

#include "constness.hxx"
#include "view.hxx"
#include "tensor_like.hxx"

namespace cpie::mpl
{
    template <typename T>
    bool constexpr is_expression_v = is_tensor_like_v<T> && is_view_v<T> && is_const_v<T>;

    namespace concepts
    {
        template <typename T>
        concept PieExp = is_expression_v<T>;

    } // namespace concepts

} /*end cpie::mpl*/

#endif // CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_EXPRESSION_HPP