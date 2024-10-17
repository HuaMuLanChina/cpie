#include "mpl/shape.hpp"
#include "mpl/utls/shape_format.hpp"
#include "../view_macros.hpp"

namespace cpie::mpl
{
    namespace views
    {
        template <typename _TensorLike0, typename _TensorLike1, typename _BinaryOp>
        class binary
        {
            using shape0 = dimension_t<_TensorLike0>;
            using shape1 = dimension_t<_TensorLike1>;

        public:
            using value_type = decltype(std::declval<_BinaryOp>()(std::declval<value_type_t<_TensorLike0>>(), std::declval<value_type_t<_TensorLike1>>()));
            using shape = shape_idx::broadcasting_shape_t<shape0, shape1>;

            constexpr explicit binary(const _TensorLike0 &t0, const _TensorLike1 &t1) : _oprand0{t0}, _oprand1{t1}
            {
            }

            /// @brief Get a coordinate
            /// @tparam K coordinate to get
            /// @return the coordinate
            template <t_dimension K>
            constexpr value_type get() const
            {
                using sel = shape_idx::map_linear_2_select_t<shape, K>;
                using sel0 = shape_idx::map_back_broadcasting_select_t<shape, sel, shape0>;
                using sel1 = shape_idx::map_back_broadcasting_select_t<shape, sel, shape1>;
                return _op(cpie::mpl::get<sel0>(_oprand0), cpie::mpl::get<sel1>(_oprand1));
            }

            /// @brief Get a coordinate
            /// @tparam K coordinate to get
            /// @return the coordinate
            template <t_dimension... K>
                requires(shape::size() == sizeof...(K)) && (shape::size() > 1)
            constexpr value_type get() const
            {
                using sel = shape_idx::select<K...>;
                using sel0 = shape_idx::map_back_broadcasting_select_t<shape, sel, shape0>;
                using sel1 = shape_idx::map_back_broadcasting_select_t<shape, sel, shape1>;
                return _op(cpie::mpl::get<sel0>(_oprand0), cpie::mpl::get<sel1>(_oprand1));
            }

        private:
            _BinaryOp _op{};
            const _TensorLike0 &_oprand0;
            const _TensorLike1 &_oprand1;
        };

        template <typename _BinaryOp, typename _TensorLike0, typename _TensorLike1>
        constexpr auto make_exp_binary::make_view(const _TensorLike0 &t0, const _TensorLike1 &t1)
        {
            return binary<_TensorLike0, _TensorLike1, _BinaryOp>(t0, t1);
        }
    } // namespace views

    template <typename _BinaryOp, typename _TensorLike0, typename _TensorLike1>
    constexpr auto bop(const _TensorLike0 &t0, const _TensorLike1 &t1)
    {
        return views::make_exp_binary::template make_view<_BinaryOp>(t0, t1);
    }

    namespace traits
    {
        template <typename _TensorLike0, typename _TensorLike1, typename _BinaryOp>
        struct is_contiguous<binary<_TensorLike0, _TensorLike1, _BinaryOp>> : std::false_type
        {
        };

        CPIE_EXP_TRAITS_DEFINE_KS_T3(binary, _TensorLike0, _TensorLike1, _BinaryOp, binary)

        // template <typename _TensorLike0, typename _TensorLike1, typename _BinaryOp>
        // struct is_const<binary<_TensorLike0, _TensorLike1, _BinaryOp>> : std::true_type
        // {
        // };

        // template <typename _TensorLike0, typename _TensorLike1, typename _BinaryOp>
        // struct is_view<binary<_TensorLike0, _TensorLike1, _BinaryOp>> : std::true_type
        // {
        // };

        // template <typename _TensorLike0, typename _TensorLike1, typename _BinaryOp>
        // struct dimension<binary<_TensorLike0, _TensorLike1, _BinaryOp>>
        // {
        //     using type = binary<_TensorLike0, _TensorLike1, _BinaryOp>::shape;
        // };

        // template <typename _TensorLike0, typename _TensorLike1, typename _BinaryOp>
        // struct value_type<binary<_TensorLike0, _TensorLike1, _BinaryOp>>
        // {
        //     using type = binary<_TensorLike0, _TensorLike1, _BinaryOp>::value_type;
        // };

        // template <typename _TensorLike0, typename _TensorLike1, typename _BinaryOp>
        // struct type_name<binary<_TensorLike0, _TensorLike1, _BinaryOp>>
        // {
        //     inline constexpr static const std::string name()
        //     {
        //         const std::string a = type_name<typename binary<_TensorLike0, _TensorLike1, _BinaryOp>::shape>::name();
        //         const std::string b = a + type_name<typename binary<_TensorLike0, _TensorLike1, _BinaryOp>::value_type>::name();
        //         const std::string c = "binary:" + b;
        //         return c;
        //     }
        // };

        // template <typename _TensorLike0, typename _TensorLike1, typename _BinaryOp>
        // struct repr<binary<_TensorLike0, _TensorLike1, _BinaryOp>>
        // {
        //     constexpr static std::string str(const binary<_TensorLike0, _TensorLike1, _BinaryOp> &v)
        //     {
        //         return utls::shape_format(v);
        //     }
        // };

        // template <typename _TensorLike0, typename _TensorLike1, typename _BinaryOp, t_dimension... K>
        // struct access<binary<_TensorLike0, _TensorLike1, _BinaryOp>, K...>
        // {
        //     static constexpr decltype(auto) get(const binary<_TensorLike0, _TensorLike1, _BinaryOp> &p)
        //     {
        //         return p.template get<K...>();
        //     }
        // };
    } // namespace traits
} // namespace cpie::mpl