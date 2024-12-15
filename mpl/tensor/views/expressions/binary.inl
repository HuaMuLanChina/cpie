#include "mpl/utls/shape_format.hxx"
#include "mpl/tensor/views/VIEW_DEFINATION.HXX"

namespace cpie
{
    namespace views
    {
        template <concepts::PieTensorLike T0, concepts::PieTensorLike T1, typename _BinaryOp>
            requires(shape_idx::is_shape_broadcasting_v<dimension_t<T0>, dimension_t<T1>>)
        class binary
        {
            using shape0 = dimension_t<T0>;
            using shape1 = dimension_t<T1>;

        public:
            using refer_type0 = std::conditional_t<concepts::PieView<T0>, std::add_const_t<T0>, std::add_lvalue_reference_t<std::add_const_t<T0>>>;
            using refer_type1 = std::conditional_t<concepts::PieView<T1>, std::add_const_t<T1>, std::add_lvalue_reference_t<std::add_const_t<T1>>>;
            using value_type = decltype(std::declval<_BinaryOp>()(std::declval<value_type_t<T0>>(), std::declval<value_type_t<T1>>()));
            using shape = shape_idx::broadcasting_shape_t<shape0, shape1>;

            constexpr explicit binary(const T0 &v0, const T1 &v1, _BinaryOp binaryF) : _ref0{v0}, _ref1{v1}, _op{binaryF}
            {
            }

            constexpr explicit binary(const T0 &v0, T1 &&v1, _BinaryOp binaryF) : _ref0{v0}, _ref1{v1}, _op{binaryF}
            {
                static_assert(concepts::PieViewMoveConstructible<T1>, "construct expression from temporary (2nd arg). check your expression.");
            }

            constexpr explicit binary(T0 &&v0, const T1 &v1, _BinaryOp binaryF) : _ref0{v0}, _ref1{v1}, _op{binaryF}
            {
                static_assert(concepts::PieViewMoveConstructible<T0>, "construct expression from temporary (1st arg). check your expression.");
            }

            constexpr explicit binary(T0 &&v0, T1 &&v1, _BinaryOp binaryF) : _ref0{v0}, _ref1{v1}, _op{binaryF}
            {
                static_assert((concepts::PieViewMoveConstructible<T0>) || (concepts::PieViewMoveConstructible<T1>), "construct expression from temporary. check your expression.");
            }

            /// @brief Set use a flattened linear address K
            /// @tparam K  to get
            /// @return the data at K
            CPIE_EXP_TENSOR_K_GET_DECLARE
            {
                using sel = shape_idx::map_linear_2_select_t<shape, K>;
                using sel0 = shape_idx::map_back_broadcasting_select_t<shape, sel, shape0>;
                using sel1 = shape_idx::map_back_broadcasting_select_t<shape, sel, shape1>;
                return _op(cpie::get<sel0>(_ref0), cpie::get<sel1>(_ref1));
            }

            /// @brief Use indices K to select data
            /// @tparam K indices
            /// @return the data at K
            CPIE_EXP_TENSOR_KS_GET_DECLARE
            {
                using sel = shape_idx::select<K...>;
                using sel0 = shape_idx::map_back_broadcasting_select_t<shape, sel, shape0>;
                using sel1 = shape_idx::map_back_broadcasting_select_t<shape, sel, shape1>;
                return _op(cpie::get<sel0>(_ref0), cpie::get<sel1>(_ref1));
            }

        private:
            _BinaryOp _op;
            refer_type0 _ref0;
            refer_type1 _ref1;
        };

    } // namespace views

    template <typename T0, typename T1, typename _BinaryOp>
    constexpr auto x_binary(T0 &&t0, T1 &&t1, _BinaryOp binaryF)
    {
        using NoRefer0 = std::remove_reference_t<T0>;
        using NoRefer1 = std::remove_reference_t<T1>;
        return views::binary<NoRefer0, NoRefer1, _BinaryOp>(std::forward<T0>(t0), std::forward<T1>(t1), binaryF);
    }

    template <template <typename> class _TBinaryOp, typename T0, typename T1>
    constexpr auto x_binary(T0 &&t0, T1 &&t1)
    {
        return x_binary(std::forward<T0>(t0), std::forward<T1>(t1), _TBinaryOp<std::common_type_t<value_type_t<T0>, value_type_t<T1>>>{});
    };

    namespace traits
    {
        template <typename T0, typename T1, typename _BinaryOp>
        struct is_bijective<binary<T0, T1, _BinaryOp>> : std::false_type
        {
        };

        template <typename T0, typename T1, typename _BinaryOp>
        struct trace<binary<T0, T1, _BinaryOp>>
        {
            using type = T0;
        };

        CPIE_EXP_TRAITS_DEFINE_KS_T3(binary, T0, T1, _BinaryOp, binary)

    } // namespace traits

    namespace operators::pipes
    {
        namespace details
        {
            template <template <typename> class _TBinaryOp, typename T1>
            struct dummpy_x_binaryT
            {
                using rhs_refer_type = std::conditional_t<concepts::PieView<T1>, std::add_const_t<T1>, std::add_lvalue_reference_t<std::add_const_t<T1>>>;
                rhs_refer_type rhs;
                template <typename T0>
                _NODISCARD constexpr auto operator()(T0 &&v)
                {
                    return cpie::x_binary<_TBinaryOp>(std::forward<T0>(v), rhs);
                }
            };

            template <typename _BinaryOp, typename T1>
            struct dummpy_x_binaryFT
            {
                using rhs_refer_type = std::conditional_t<concepts::PieView<T1>, std::add_const_t<T1>, std::add_lvalue_reference_t<std::add_const_t<T1>>>;
                rhs_refer_type rhs;
                _BinaryOp bop;
                template <typename T0>
                _NODISCARD constexpr auto operator()(T0 &&v)
                {
                    return cpie::x_binary(std::forward<T0>(v), rhs, bop);
                }
            };
        } // namespace details

        template <template <typename> class _TBinaryOp, typename T1>
        _NODISCARD constexpr auto x_binary(T1 &&v)
        {
            using NoRefer = std::remove_reference_t<T1>;
            return details::dummpy_x_binaryT<_TBinaryOp, NoRefer>{std::forward<T1>(v)};
        }

        template <template <typename> class _TBinaryOp, typename T0, typename T1>
        _NODISCARD constexpr auto operator|(T0 &&v, details::dummpy_x_binaryT<_TBinaryOp, T1> dummy)
        {
            return dummy.template operator()(std::forward<T0>(v));
        }

        template <typename _BinaryOp, typename T1>
        _NODISCARD constexpr auto x_binary(T1 &&v, _BinaryOp bop)
        {
            using NoRefer = std::remove_reference_t<T1>;
            return details::dummpy_x_binaryFT<_BinaryOp, NoRefer>{std::forward<T1>(v), bop};
        }

        template <typename _BinaryOp, typename T0, typename T1>
        _NODISCARD constexpr auto operator|(T0 &&v, details::dummpy_x_binaryFT<_BinaryOp, T1> dummy)
        {
            return dummy.template operator()(std::forward<T0>(v));
        }

    } // namespace operators::pipes
} // namespace cpie