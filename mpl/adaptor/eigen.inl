#include "mpl/virtual_primary_template.hpp"
#include "mpl/core/shape.hpp"
#include "mpl/tensor.hpp"

namespace cpie::traits
{
    template <typename T, int Rows, int Cols>
    struct is_tensor_like<Eigen::Matrix<T, Rows, Cols>> : std::true_type
    {
    };

    template <typename T, int Rows, int Cols>
    struct is_tensor_like<const Eigen::Matrix<T, Rows, Cols>> : std::true_type
    {
    };

    template <typename T, int Rows, int Cols>
    struct is_const<Eigen::Matrix<T, Rows, Cols>> : std::false_type
    {
    };

    template <typename T, int Rows, int Cols>
    struct is_const<const Eigen::Matrix<T, Rows, Cols>> : std::true_type
    {
    };

    template <typename T, int Rows, int Cols>
    struct is_bijective<Eigen::Matrix<T, Rows, Cols>> : std::true_type
    {
    };

    template <typename T, int Rows, int Cols>
    struct is_bijective<const Eigen::Matrix<T, Rows, Cols>> : std::true_type
    {
    };

    template <typename T, int Rows, int Cols>
    struct is_contiguous<Eigen::Matrix<T, Rows, Cols>> : std::true_type
    {
    };

    template <typename T, int Rows, int Cols>
    struct is_contiguous<const Eigen::Matrix<T, Rows, Cols>> : std::true_type
    {
    };

    template <typename T, int Rows, int Cols>
    struct is_view<Eigen::Matrix<T, Rows, Cols>> : std::false_type
    {
    };

    template <typename T, int Rows, int Cols>
    struct is_view<const Eigen::Matrix<T, Rows, Cols>> : std::false_type
    {
    };

    template <typename T, int Rows, int Cols>
    struct dimension<Eigen::Matrix<T, Rows, Cols>>
    {
        using type = shape_idx::shape<Rows, Cols>;
    };

    template <typename T, int Rows, int Cols>
    struct dimension<const Eigen::Matrix<T, Rows, Cols>>
    {
        using type = typename dimension<Eigen::Matrix<T, Rows, Cols>>::type;
    };

    template <typename T, int Rows, int Cols, t_dimension L>
    struct access<Eigen::Matrix<T, Rows, Cols>, L>
    {
        using _T = Eigen::Matrix<T, Rows, Cols>;
        using value_type = typename value_type<_T>::type;
        using shape = dimension_t<_T>;
        using sel = shape_idx::map_linear_2_select_t<shape, L>;

        static constexpr decltype(auto) get(const _T &p)
        {
            return p(shape_idx::front_v<sel>, shape_idx::back_v<sel>);
        }

        static void set(_T &p, const value_type &v)
        {
            p(shape_idx::front_v<sel>, shape_idx::back_v<sel>) = v;
        }
    };

    template <typename T, int Rows, int Cols, t_dimension R, t_dimension C>
    struct access<Eigen::Matrix<T, Rows, Cols>, R, C>
    {
        using _T = Eigen::Matrix<T, Rows, Cols>;
        using value_type = typename value_type<_T>::type;

        static constexpr decltype(auto) get(const _T &p)
        {
            return p(R, C);
        }

        static void set(_T &p, const value_type &v)
        {
            p(R, C) = v;
        }
    };

    template <typename T, int Rows, int Cols, t_dimension R, t_dimension C>
    struct access<const Eigen::Matrix<T, Rows, Cols>, R, C>
    {
        using _T = const Eigen::Matrix<T, Rows, Cols>;

        static constexpr _T::const_reference get(const _T &p)
        {
            return p(R, C);
        }
    };

    template <typename T, int Rows, int Cols, t_dimension L>
    struct access<const Eigen::Matrix<T, Rows, Cols>, L>
    {
        using _T = const Eigen::Matrix<T, Rows, Cols>;
        using value_type = typename value_type<_T>::type;
        using shape = dimension_t<_T>;
        using sel = shape_idx::map_linear_2_select_t<shape, L>;

        static constexpr _T::const_reference get(const _T &p)
        {
            return p(shape_idx::front_v<sel>, shape_idx::back_v<sel>);
        }
    };

    template <typename T, int Rows, int Cols>
    struct value_type<Eigen::Matrix<T, Rows, Cols>>
    {
        using type = T;
    };

    template <typename T, int Rows, int Cols>
    struct value_type<const Eigen::Matrix<T, Rows, Cols>>
    {
        using type = T;
    };

    template <typename T, int Rows, int Cols>
    struct type_name<Eigen::Matrix<T, Rows, Cols>>
    {
        inline constexpr static const std::string name()
        {
            return "Eigen::Matrix" + type_name<dimension_t<Eigen::Matrix<T, Rows, Cols>>>::name() + type_name<typename value_type<Eigen::Matrix<T, Rows, Cols>>::type>::name();
        }
    };

    template <typename T, int Rows, int Cols>
    struct type_name<const Eigen::Matrix<T, Rows, Cols>>
    {
        inline constexpr static const std::string name()
        {
            return "const " + type_name<Eigen::Matrix<T, Rows, Cols>>::name();
        }
    };

    template <typename T, int Rows, int Cols>
    struct repr<Eigen::Matrix<T, Rows, Cols>>
    {
        using _T = Eigen::Matrix<T, Rows, Cols>;
        constexpr static std::string str(const _T &v)
        {
            return utls::shape_format(v);
        }
    };

    template <typename T, int Rows, int Cols>
    struct repr<const Eigen::Matrix<T, Rows, Cols>>
    {
        using _T = const Eigen::Matrix<T, Rows, Cols>;
        constexpr static std::string str(const _T &v)
        {
            return utls::shape_format(v);
        }
    };

    template <typename T, int Rows, int Cols>
    struct value_ptr<Eigen::Matrix<T, Rows, Cols>>
    {
        static auto ptr(const Eigen::Matrix<T, Rows, Cols> &v)
        {
            return v.data();
        }
    };

    template <typename T, int Rows, int Cols>
    struct value_ptr<const Eigen::Matrix<T, Rows, Cols>>
    {
        static auto ptr(const Eigen::Matrix<T, Rows, Cols> &v)
        {
            return v.data();
        }
    };
} // namespace cpie::traits