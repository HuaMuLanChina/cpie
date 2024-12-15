#include "mpl/core/shape.hpp"
#include "mpl/utls/shape_format.hxx"
#include "mpl/tensor/views/VIEW_DEFINATION.HXX"

namespace cpie
{
    namespace views
    {
        template <concepts::PieTensorLike T, typename _UnaryOp>
        class unary
        {
        public:
            using refer_type = std::conditional_t<concepts::PieView<T>, std::add_const_t<T>, std::add_lvalue_reference_t<std::add_const_t<T>>>;
            using value_type = decltype(std::declval<_UnaryOp>()(std::declval<value_type_t<T>>()));
            using shape = dimension_t<T>;

            constexpr explicit unary(const T &v, _UnaryOp unaryF) : _ref{v}, _op{unaryF}
            {
            }

            constexpr explicit unary(T &&v, _UnaryOp unaryF) : _ref{v}, _op{unaryF}
            {
                static_assert(concepts::PieViewMoveConstructible<T>, "construct expression from temporary. check your expression.");
            }

            /// @brief Set use a flattened linear address K
            /// @tparam K  to get
            /// @return the data at K
            CPIE_EXP_TENSOR_K_GET_DECLARE
            {
                return _op(cpie::get<K>(_ref));
            }

            /// @brief Use indices K to select data
            /// @tparam K indices
            /// @return the data at K
            CPIE_EXP_TENSOR_KS_GET_DECLARE
            {
                return _op(cpie::get<K...>(_ref));
            }

        private:
            _UnaryOp _op;
            refer_type _ref;
        };

    } // namespace views

    template <typename T, typename _UnaryOp>
    constexpr auto x_unary(T &&t, _UnaryOp unaryF)
    {
        using NoRefer = std::remove_reference_t<T>;
        return views::unary<NoRefer, _UnaryOp>(std::forward<T>(t), unaryF);
    }

    template <template <typename> class _TUnaryOp, typename T>
    constexpr auto x_unary(T &&t)
    {
        return x_unary(std::forward<T>(t), _TUnaryOp<value_type_t<T>>{});
    }

    namespace traits
    {
        template <typename T, typename _UnaryOp>
        struct is_bijective<unary<T, _UnaryOp>> : is_bijective<T>
        {
        };

        template <typename T, typename _UnaryOp>
        struct trace<unary<T, _UnaryOp>>
        {
            using type = T;
        };

        CPIE_EXP_TRAITS_DEFINE_KS_T2(unary, T, _UnaryOp, unary)

    } // namespace traits

    namespace operators::pipes
    {
        CPIE_MPL_PIPES_DEF_FN(x_unary, CPIE_MACRO_ARG(typename _UnaryOp), _UnaryOp)
        CPIE_MPL_PIPES_DEF_WITH_TARGS(x_unary, CPIE_MACRO_ARG(template <typename> class _TUnaryOp), CPIE_MACRO_ARG(_TUnaryOp))
    } // namespace operators::pipes
} // namespace cpie