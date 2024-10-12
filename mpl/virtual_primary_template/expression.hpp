#ifndef CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_EXPRESSION_HPP
#define CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_EXPRESSION_HPP

#include "constness.hpp"
#include "view.hpp"

namespace cpie
{
    namespace mpl
    {
        template <typename T>
        bool constexpr is_expression_v = traits::is_view<T>::value && traits::is_const<T>::value;
    } /*end mpl*/
} /*end cpie*/

#endif//CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_EXPRESSION_HPP