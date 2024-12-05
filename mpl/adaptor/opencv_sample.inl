#include "mpl/virtual_primary_template.hpp"
#include "mpl/core/shape.hpp"
#include "mpl/tensor.hpp"

#define _IMG_HEIGHT 64
#define _IMG_WITH 64
#define _IMG_CH 3

namespace cpie::traits
{
    template <typename T>
    struct is_tensor_like<cv::Mat_<T>> : std::true_type
    {
    };

    template <typename T>
    struct is_tensor_like<const cv::Mat_<T>> : std::true_type
    {
    };

    template <typename T>
    struct is_const<cv::Mat_<T>> : std::false_type
    {
    };

    template <typename T>
    struct is_const<const cv::Mat_<T>> : std::true_type
    {
    };

    template <typename T>
    struct is_bijective<cv::Mat_<T>> : std::true_type
    {
    };

    template <typename T>
    struct is_bijective<const cv::Mat_<T>> : std::true_type
    {
    };

    template <typename T>
    struct is_contiguous<cv::Mat_<T>> : std::false_type
    {
    };

    template <typename T>
    struct is_contiguous<const cv::Mat_<T>> : std::false_type
    {
    };

    template <typename T>
    struct is_view<cv::Mat_<T>> : std::false_type
    {
    };

    template <typename T>
    struct is_view<const cv::Mat_<T>> : std::false_type
    {
    };

    template <typename T>
    struct dimension<cv::Mat_<T>>
    {
        using type = shape_idx::shape<_IMG_HEIGHT, _IMG_WITH, _IMG_CH>;
    };

    template <typename T>
    struct dimension<const cv::Mat_<T>>
    {
        using type = typename dimension<cv::Mat_<T>>::type;
    };

    template <typename T, t_dimension L>
    struct access<cv::Mat_<T>, L>
    {
        using _T = cv::Mat_<T>;
        using value_type = typename value_type<_T>::type;
        using shape = dimension_t<_T>;
        using sel = shape_idx::map_linear_2_select_t<shape, L>;

        static constexpr decltype(auto) get(const _T &p)
        {
            return cpie::get<sel>(p);
        }

        static void set(_T &p, const value_type &v)
        {
            cpie::set<sel>(p, v);
        }
    };

    template <typename T, t_dimension Rows, t_dimension Cols, t_dimension Channels>
    struct access<cv::Mat_<T>, Rows, Cols, Channels>
    {
        using _T = cv::Mat_<T>;
        using value_type = typename value_type<_T>::type;

        static constexpr decltype(auto) get(const _T &p)
        {
            return p.template at<T>(Rows, Cols)[Channels];
        }

        static void set(_T &p, const value_type &v)
        {
            p.template at<T>(Rows, Cols)[Channels] = v;
        }
    };

    template <typename T, t_dimension Rows, t_dimension Cols, t_dimension Channels>
    struct access<const cv::Mat_<T>, Rows, Cols, Channels>
    {
        using _T = const cv::Mat_<T>;

        static constexpr decltype(auto) get(const _T &p)
        {
            return p.template at<T>(Rows, Cols)[Channels];
        }
    };

    template <typename T, t_dimension L>
    struct access<const cv::Mat_<T>, L>
    {
        using _T = const cv::Mat_<T>;
        using value_type = typename value_type<_T>::type;
        using shape = dimension_t<_T>;
        using sel = shape_idx::map_linear_2_select_t<shape, L>;

        static constexpr _T::const_reference get(const _T &p)
        {
            return cpie::get<sel>(p);
        }
    };

    template <typename T>
    struct value_type<cv::Mat_<T>>
    {
        using type = T;
    };

    template <typename T>
    struct value_type<const cv::Mat_<T>>
    {
        using type = T;
    };

    template <typename T>
    struct type_name<cv::Mat_<T>>
    {
        inline constexpr static const std::string name()
        {
            return "Opencv::Mat" + type_name<dimension_t<cv::Mat_<T>>>::name() + type_name<typename value_type<cv::Mat_<T>>::type>::name();
        }
    };

    template <typename T>
    struct type_name<const cv::Mat_<T>>
    {
        inline constexpr static const std::string name()
        {
            return "const " + type_name<cv::Mat_<T>>::name();
        }
    };

    template <typename T>
    struct repr<cv::Mat_<T>>
    {
        using _T = cv::Mat_<T>;
        constexpr static std::string str(const _T &v)
        {
            return utls::shape_format(v);
        }
    };

    template <typename T>
    struct repr<const cv::Mat_<T>>
    {
        using _T = const cv::Mat_<T>;
        constexpr static std::string str(const _T &v)
        {
            return utls::shape_format(v);
        }
    };

    template <typename T>
    struct value_ptr<cv::Mat_<T>>
    {
        static auto ptr(const cv::Mat_<T> &v)
        {
            return v.data;
        }
    };

    template <typename T>
    struct value_ptr<const cv::Mat_<T>>
    {
        static auto ptr(const cv::Mat_<T> &v)
        {
            return v.data;
        }
    };
} // namespace cpie::traits