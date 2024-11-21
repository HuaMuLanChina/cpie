#ifndef CPIE_MPL_POINT_HXX
#define CPIE_MPL_POINT_HXX

#include "mpl/virtual_primary_template.hpp"
#include "mpl/core/shape.hpp"

#define TRAITS_DECLARE(X)                                \
    template <typename Data_Type, t_dimension Dimension> \
    struct X<point<Data_Type, Dimension>>;

namespace cpie::mpl
{
    /*!
    \brief 点
    \details 几何表示点.
    \ingroup geometry
    \tparam Data_Type 坐标数据类型
    \tparam Dimension 坐标数据维度
    */
    template <typename Data_Type, t_dimension Dimension>
    class point;

    using point2f = point<float, 2>;
    using point3f = point<float, 3>;
    using point4f = point<float, 4>;

    using point2d = point<double, 2>;
    using point3d = point<double, 3>;
    using point4d = point<double, 4>;

    namespace traits
    {
        TRAITS_DECLARE(is_tensor_like)
        TRAITS_DECLARE(is_const)
        TRAITS_DECLARE(is_bijective)
        TRAITS_DECLARE(is_contiguous)
        TRAITS_DECLARE(is_view)
        TRAITS_DECLARE(dimension)
        TRAITS_DECLARE(value_type)
        TRAITS_DECLARE(type_name)
        TRAITS_DECLARE(repr)

        template <typename Data_Type, t_dimension Dimension, t_dimension K>
        struct access<point<Data_Type, Dimension>, K>;
    } /*end traits*/
} /*end cpie::mpl*/

#undef TRAITS_DECLARE

#endif