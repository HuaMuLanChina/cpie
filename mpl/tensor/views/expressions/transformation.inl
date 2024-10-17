#include "mpl/utls/shape_format.hpp"
#include "../view_macros.hpp"
namespace cpie::mpl
{
    namespace views
    {
        template <typename T, typename F>
        class transformation
        {
        public:
            using value_type = decltype(F{}(std::declval<value_type_t<T>>()));
            using shape = dimension_t<T>;
            constexpr explicit transformation(const T &v, F f) : _value{v}, _f{f}
            {
            }

            /// @brief Get a coordinate
            /// @tparam K coordinate to get
            /// @return the coordinate
            template <t_dimension K>
            constexpr value_type get() const
            {
                return _f(cpie::mpl::get<K>(_value));
            }

            /// @brief Get a coordinate
            /// @tparam K coordinate to get
            /// @return the coordinate
            template <t_dimension... K>
                requires(shape::size() == sizeof...(K)) && (shape::size() > 1)
            constexpr value_type get() const
            {
                return _f(cpie::mpl::get<K...>(_value));
            }

        private:
            F _f;
            const T &_value;
        };

        template <typename _TensorLike, typename F>
        constexpr auto make_exp_transformation::make_view(const _TensorLike &t, F f)
        {
            return transformation<_TensorLike, F>(t, f);
        };
    }

    template <typename _TensorLike, typename F>
    constexpr auto transform(const _TensorLike &t, F f)
    {
        return views::make_exp_transformation::template make_view(t, f);
    }

    namespace traits
    {
        using namespace views;

        template <typename _TensorLike, typename F>
        struct is_contiguous<transformation<_TensorLike, F>> : std::false_type
        {
        };

        CPIE_EXP_TRAITS_DEFINE_KS_T2(transformation, _TensorLike, F, transformation)

        // template <typename T, typename F>
        // struct is_const<transformation<T, F>> : std::true_type
        // {
        // };

        // template <typename T, typename F>
        // struct is_view<transformation<T, F>> : std::true_type
        // {
        // };

        // template <typename T, typename F>
        // struct dimension<transformation<T, F>>
        // {
        //     using type = transformation<T, F>::shape;
        // };

        // template <typename T, typename F, t_dimension... K>
        // struct access<transformation<T, F>, K...>
        // {
        //     static constexpr decltype(auto) get(const transformation<T, F> &p)
        //     {
        //         return p.template get<K...>();
        //     }
        // };

        // template <typename T, typename F>
        // struct value_type<transformation<T, F>>
        // {
        //     using type = transformation<T, F>::value_type;
        // };

        // template <typename T, typename F>
        // struct type_name<transformation<T, F>>
        // {
        //     inline constexpr static const std::string name()
        //     {
        //         const std::string a = type_name<typename transformation<T, F>::shape>::name();
        //         const std::string b = a + type_name<value_type_t<T>>::name();
        //         const std::string c = "transformation:" + b;
        //         return c;
        //     }
        // };

        // template <typename T, typename F>
        // struct repr<transformation<T, F>>
        // {
        //     constexpr static std::string str(const transformation<T, F> &v)
        //     {
        //         return utls::shape_format(v);
        //     }
        // };
    }
} // namespace cpie::mpl
