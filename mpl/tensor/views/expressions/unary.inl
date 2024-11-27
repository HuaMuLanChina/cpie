#include "mpl/core/shape.hpp"
#include "mpl/utls/shape_format.hxx"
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

            /// @brief Set use a flattened linear address K
            /// @tparam K  to get
            /// @return the data at K
            CPIE_EXP_TENSOR_K_GET_DECLARE
            {
                return _op(cpie::mpl::get<K>(_oprand));
            }

            /// @brief Use indices K to select data
            /// @tparam K indices
            /// @return the data at K
            CPIE_EXP_TENSOR_KS_GET_DECLARE
            {
                return _op(cpie::mpl::get<K...>(_oprand));
            }

        private:
            _UnaryOp _op;
            const _TensorLike &_oprand;
        };

    } // namespace views

    template <concepts::PieTensorLike _TensorLike, typename _UnaryOp>
    constexpr auto x_unary(const _TensorLike &t, _UnaryOp unaryF)
    {
        return views::unary<_TensorLike, _UnaryOp>(t, unaryF);
    }

    template <template <typename> class _TUnaryOp, concepts::PieTensorLike _TensorLike>
    constexpr auto x_unary(const _TensorLike &t)
    {
        return x_unary(t, _TUnaryOp<value_type_t<_TensorLike>>{});
    }

    namespace traits
    {
        template <typename _TensorLike, typename _UnaryOp>
        struct is_bijective<unary<_TensorLike, _UnaryOp>> : is_bijective<_TensorLike>
        {
        };

        CPIE_EXP_TRAITS_DEFINE_KS_T2(unary, _TensorLike, _UnaryOp, unary)

    } // namespace traits

    namespace operators::pipes
    {
        namespace details
        {
            template <typename _UnaryOp>
            struct dummy_x_unaryFT
            {
                _UnaryOp uop;
                template <concepts::PieTensorLike T>
                _NODISCARD constexpr auto operator()(const T &v) const
                {
                    return cpie::mpl::x_unary(v, uop);
                }
            };
        } // namespace details

        template <typename _UnaryOp>
        constexpr auto x_unary(_UnaryOp uop)
        {
            return details::dummy_x_unaryFT<_UnaryOp>{uop};
        }

        template <typename _UnaryOp, concepts::PieTensorLike T>
        constexpr auto operator|(const T &v, details::dummy_x_unaryFT<_UnaryOp> dummy)
        {
            return dummy.template operator()(v);
        }

        CPIE_MPL_PIPES_CONST_DEF_WITH_TARGS(x_unary, CPIE_MACRO_ARG(template <typename> class _TUnaryOp), CPIE_MACRO_ARG(_TUnaryOp))
    } // namespace operators::pipes
} // namespace cpie::mpl