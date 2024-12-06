#ifndef CPIE_MPL_ADAPTOR_EIGEN_HXX
#define CPIE_MPL_ADAPTOR_EIGEN_HXX

#include "mpl/virtual_primary_template.hxx"
#include "mpl/core/shape.hxx"
#include <Eigen/Core>

#define TRAITS_DECLARE0(X)                    \
    template <typename T, int Rows, int Cols> \
    struct X<Eigen::Matrix<T, Rows, Cols>>;

#define TRAITS_DECLARE1(X)                    \
    template <typename T, int Rows, int Cols> \
    struct X<const Eigen::Matrix<T, Rows, Cols>>;

#define TRAITS_DECLARE(X) \
    TRAITS_DECLARE0(X)    \
    TRAITS_DECLARE1(X)

namespace cpie::traits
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
    TRAITS_DECLARE(value_ptr)

    template <typename T, int Rows, int Cols, t_dimension L>
    struct access<Eigen::Matrix<T, Rows, Cols>, L>;

    template <typename T, int Rows, int Cols, t_dimension R, t_dimension C>
    struct access<Eigen::Matrix<T, Rows, Cols>, R, C>;

    template <typename T, int Rows, int Cols, t_dimension L>
    struct access<const Eigen::Matrix<T, Rows, Cols>, L>;

    template <typename T, int Rows, int Cols, t_dimension R, t_dimension C>
    struct access<const Eigen::Matrix<T, Rows, Cols>, R, C>;
}

#undef TRAITS_DECLARE0
#undef TRAITS_DECLARE1
#undef TRAITS_DECLARE

#endif