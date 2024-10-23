#include "mpl/shape.hpp"
#include "mpl/utls/shape_format.hpp"
#include "mpl/tensor/views/VIEW_DEFINATION.HXX"

namespace cpie::mpl
{
    namespace views
    {
        template <concepts::PieTensorLike _TensorLike, typename _UnaryOp>
        class unary
        {
        public:
            using value_type = decltype(std::declval<_UnaryOp>()(std::declval<value_type_t<_TensorLike>>()));
            using shape = dimension_t<_TensorLike>;

            constexpr explicit unary(const _TensorLike &t, _UnaryOp unaryF) : _oprand{t}, _op{unaryF}
            {
            }

            /// @brief Get a coordinate
            /// @tparam K coordinate to get
            /// @return the coordinate
            template <t_dimension K>
            constexpr value_type get() const
            {
                return _op(cpie::mpl::get<K>(_oprand));
            }

            /// @brief Get a coordinate
            /// @tparam K coordinate to get
            /// @return the coordinate
            template <t_dimension... K>
                requires(shape::size() == sizeof...(K)) && (shape::size() > 1)
            constexpr value_type get() const
            {
                return _op(cpie::mpl::get<K...>(_oprand));
            }

        private:
            _UnaryOp _op;
            const _TensorLike &_oprand;
        };

        template <typename _TensorLike, typename _UnaryOp>
        constexpr auto make_exp_unary::make_view(const _TensorLike &t, _UnaryOp unaryF)
        {
            return unary<_TensorLike, _UnaryOp>(t, unaryF);
        }
    } // namespace views

    template <concepts::PieTensorLike _TensorLike, typename _UnaryOp>
    constexpr auto x_unary(const _TensorLike &t, _UnaryOp unaryF)
    {
        return views::make_exp_unary::template make_view(t, unaryF);
    }

    template <template <typename> class _TUnaryOp, concepts::PieTensorLike _TensorLike>
    constexpr auto x_unary(const _TensorLike &t)
    {
        return x_unary(t, _TUnaryOp<value_type_t<_TensorLike>>{});
    }

    namespace traits
    {

        template <typename _TensorLike, typename _UnaryOp>
        struct is_contiguous<unary<_TensorLike, _UnaryOp>> : std::false_type
        {
        };

        CPIE_EXP_TRAITS_DEFINE_KS_T2(unary, _TensorLike, _UnaryOp, unary)

    } // namespace traits
} // namespace cpie::mpl