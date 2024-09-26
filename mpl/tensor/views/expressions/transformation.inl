#include "mpl/utls/shape_format.hpp"
namespace cpie::mpl
{
    namespace views
    {
        template <typename T, typename F>
        class transformation
        {
        public:
            using result_type = decltype(F{}(std::declval<coords_type_t<T>>()));
            using shape = dimension_t<T>;
            constexpr explicit transformation(T &v) : _value{v}
            {
            }

            /// @brief Get a coordinate
            /// @tparam K coordinate to get
            /// @return the coordinate
            template <t_dimension K>
            constexpr result_type get() const
            {
                return f(cpie::mpl::get<K>(_value));
            }

            /// @brief Get a coordinate
            /// @tparam K coordinate to get
            /// @return the coordinate
            template <t_dimension... K>
                requires(shape::size() == sizeof...(K)) && (shape::size() > 1)
            constexpr result_type get() const
            {
                return f(cpie::mpl::get<K...>(_value));
            }

        private:
            F f{};
            T &_value;
        };
    }

    namespace traits
    {
        using namespace views;

        template <typename T, typename F>
        struct is_const<transformation<T, F>> : std::true_type
        {
        };

        template <typename T, typename F>
        struct is_contiguous<transformation<T, F>> : std::false_type
        {
        };

        template <typename T, typename F>
        struct is_view<transformation<T, F>> : std::false_type
        {
        };

        template <typename T, typename F>
        struct is_const_view<transformation<T, F>> : std::false_type
        {
        };

        template <typename T, typename F>
        struct dimension<transformation<T, F>>
        {
            using type = transformation<T, F>::shape;
        };

        template <typename T, typename F, t_dimension... K>
        struct access<transformation<T, F>, K...>
        {
            static constexpr decltype(auto) get(const transformation<T, F> &p)
            {
                return p.template get<K...>();
            }
        };

        template <typename T, typename F>
        struct tag<transformation<T, F>>
        {
            using type = tensor_tag;
        };

        template <typename T, typename F>
        struct data_type<transformation<T, F>>
        {
            using type = transformation<T, F>;
        };

        template <typename T, typename F>
        struct coords_type<transformation<T, F>>
        {
            using type = transformation<T, F>::result_type;
        };

        template <typename T, typename F>
        struct type_name<transformation<T, F>>
        {
            inline constexpr static const std::string name()
            {
                const std::string a = type_name<typename transformation<T, F>::shape>::name();
                const std::string b = a + type_name<coords_type_t<T>>::name();
                const std::string c = "transformation:" + b;
                // type_name<Coords_Type>::name() 必须返回const 否则会“堆分配的内存”
                return c;
            }
        };

        template <typename T, typename F>
        struct repr<transformation<T, F>>
        {
            constexpr static std::string str(const transformation<T, F> &v)
            {
                return utls::shape_format(v);
            }
        };
    }
} // namespace cpie::mpl
