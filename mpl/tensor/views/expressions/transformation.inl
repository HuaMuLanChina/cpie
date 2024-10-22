#include "mpl/utls/shape_format.hpp"
#include "mpl/tensor/views/VIEW_DEFINATION.HXX"

namespace cpie::mpl
{
    namespace views
    {
        template <concepts::PieTensorLike T, typename F>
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

    template <concepts::PieTensorLike _TensorLike, typename F>
    constexpr auto x_transform(const _TensorLike &t, F f)
    {
        return views::make_exp_transformation::template make_view(t, f);
    }

    namespace traits
    {
        // using namespace views;

        template <typename _TensorLike, typename F>
        struct is_contiguous<transformation<_TensorLike, F>> : std::false_type
        {
        };

        CPIE_EXP_TRAITS_DEFINE_KS_T2(transformation, _TensorLike, F, transformation)
    }
} // namespace cpie::mpl
