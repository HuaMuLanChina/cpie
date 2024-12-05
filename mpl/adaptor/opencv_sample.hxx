#ifndef CPIE_MPL_ADAPTOR_OPENCV_SAMPLE_HXX
#define CPIE_MPL_ADAPTOR_OPENCV_SAMPLE_HXX

#include "mpl/virtual_primary_template.hxx"
#include "mpl/core/shape.hxx"
#include <opencv2/core/mat.hpp>

#define TRAITS_DECLARE0(X) \
    template <typename T>  \
    struct X<cv::Mat_<T>>;

#define TRAITS_DECLARE1(X) \
    template <typename T>  \
    struct X<const cv::Mat_<T>>;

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

    template <typename T, t_dimension L>
    struct access<cv::Mat_<T>, L>;

    template <typename T, t_dimension Rows, t_dimension Cols, t_dimension Channels>
    struct access<cv::Mat_<T>, Rows, Cols, Channels>;

    template <typename T, t_dimension L>
    struct access<const cv::Mat_<T>, L>;

    template <typename T, t_dimension Rows, t_dimension Cols, t_dimension Channels>
    struct access<const cv::Mat_<T>, Rows, Cols, Channels>;
}

#undef TRAITS_DECLARE0
#undef TRAITS_DECLARE1
#undef TRAITS_DECLARE

#endif