#include "../view_macros.hpp"
namespace cpie::mpl
{
    namespace views
    {
        template <typename _TensorLike>
        class transpose
        {
            using original_shape = dimension_t<_TensorLike>;

        public:
            using value_type = value_type_t<_TensorLike>;
            using shape = shape_idx::reverse_t<original_shape>;

            constexpr explicit transpose(const _TensorLike &t) : _ref{t}
            {
            }

            /// @brief Get a coordinate
            /// @tparam K coordinate to get
            /// @return the coordinate
            template <t_dimension K>
            constexpr value_type get() const
            {
                using sel = shape_idx::map_linear_2_select_t<shape, K>;
                using orignal_sel = shape_idx::reverse_t<sel>;
                return cpie::mpl::get<shape_idx::map_select_2_linear_v<original_shape, orignal_sel>>(_ref);
            }

            /// @brief Get a coordinate
            /// @tparam K coordinate to get
            /// @return the coordinate
            template <t_dimension... K>
                requires(shape::size() == sizeof...(K)) && (shape::size() > 1)
            constexpr value_type get() const
            {
                using sel = shape_idx::select<K...>;
                using orignal_sel = shape_idx::reverse_t<sel>;
                return cpie::mpl::get<shape_idx::map_select_2_linear_v<original_shape, orignal_sel>>(_ref);
            }

        private:
            const _TensorLike &_ref;
        };
    } // namespace views

    namespace traits
    {
        using namespace views;

        template <typename _TensorLike>
        struct is_contiguous<transpose<_TensorLike>> : std::false_type
        {
        };

        CPIE_EXP_TRAITS_DEFINE_KS_T1(transpose, _TensorLike, transpose)

        // template <typename _TensorLike>
        // struct is_const<transpose<_TensorLike>> : std::true_type
        // {
        // };

        // template <typename _TensorLike>
        // struct is_view<transpose<_TensorLike>> : std::true_type
        // {
        // };

        // template <typename _TensorLike>
        // struct dimension<transpose<_TensorLike>>
        // {
        //     using type = transpose<_TensorLike>::shape;
        // };

        // template <typename _TensorLike>
        // struct value_type<transpose<_TensorLike>>
        // {
        //     using type = transpose<_TensorLike>::value_type;
        // };

        // template <typename _TensorLike>
        // struct type_name<transpose<_TensorLike>>
        // {
        //     inline constexpr static const std::string name()
        //     {
        //         const std::string a = type_name<typename transpose<_TensorLike>::shape>::name();
        //         const std::string b = a + type_name<typename transpose<_TensorLike>::value_type>::name();
        //         const std::string c = "transpose:" + b;
        //         return c;
        //     }
        // };

        // template <typename _TensorLike>
        // struct repr<transpose<_TensorLike>>
        // {
        //     constexpr static std::string str(const transpose<_TensorLike> &v)
        //     {
        //         return utls::shape_format(v);
        //     }
        // };

        // template <typename _TensorLike, t_dimension... K>
        // struct access<transpose<_TensorLike>, K...>
        // {
        //     static constexpr decltype(auto) get(const transpose<_TensorLike> &p)
        //     {
        //         return p.template get<K...>();
        //     }
        // };
    } // namespace traits
}