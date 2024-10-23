#include "mpl/utls/shape_format.hpp"
#include "mpl/tensor/views/VIEW_DEFINATION.HXX"

namespace cpie::mpl
{
    namespace views
    {
        template <concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1, typename _BinaryOp>
            requires(shape_idx::is_shape_broadcasting_v<dimension_t<_TensorLike0>, dimension_t<_TensorLike1>>)
        class binary
        {
            using shape0 = dimension_t<_TensorLike0>;
            using shape1 = dimension_t<_TensorLike1>;

        public:
            using value_type = decltype(std::declval<_BinaryOp>()(std::declval<value_type_t<_TensorLike0>>(), std::declval<value_type_t<_TensorLike1>>()));
            using shape = shape_idx::broadcasting_shape_t<shape0, shape1>;

            constexpr explicit binary(const _TensorLike0 &t0, const _TensorLike1 &t1, _BinaryOp binaryF) : _oprand0{t0}, _oprand1{t1}, _op{binaryF}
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
            _BinaryOp _op;
            const _TensorLike0 &_oprand0;
            const _TensorLike1 &_oprand1;
        };

        template <typename _TensorLike0, typename _TensorLike1, typename _BinaryOp>
        constexpr auto make_exp_binary::make_view(const _TensorLike0 &t0, const _TensorLike1 &t1, _BinaryOp binaryF)
        {
            return binary(t0, t1, binaryF);
        }
    } // namespace views

    template <concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1, typename _BinaryOp>
    constexpr auto x_binary(const _TensorLike0 &t0, const _TensorLike1 &t1, _BinaryOp binaryF)
    {
        return views::make_exp_binary::template make_view(t0, t1, binaryF);
    }

    template <template <typename> class _TBinaryOp, concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1>
    constexpr auto x_binary(const _TensorLike0 &t0, const _TensorLike1 &t1)
    {
        return x_binary(t0, t1, _TBinaryOp<std::common_type_t<value_type_t<_TensorLike0>, value_type_t<_TensorLike1>>>{});
    };

    namespace traits
    {
        template <typename _TensorLike0, typename _TensorLike1, typename _BinaryOp>
        struct is_contiguous<binary<_TensorLike0, _TensorLike1, _BinaryOp>> : std::false_type
        {
        };

        CPIE_EXP_TRAITS_DEFINE_KS_T3(binary, _TensorLike0, _TensorLike1, _BinaryOp, binary)

    } // namespace traits
} // namespace cpie::mpl