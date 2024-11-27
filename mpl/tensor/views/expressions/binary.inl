#include "mpl/utls/shape_format.hxx"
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

            /// @brief Set use a flattened linear address K
            /// @tparam K  to get
            /// @return the data at K
            CPIE_EXP_TENSOR_K_GET_DECLARE
            {
                using sel = shape_idx::map_linear_2_select_t<shape, K>;
                using sel0 = shape_idx::map_back_broadcasting_select_t<shape, sel, shape0>;
                using sel1 = shape_idx::map_back_broadcasting_select_t<shape, sel, shape1>;
                return _op(cpie::mpl::get<sel0>(_oprand0), cpie::mpl::get<sel1>(_oprand1));
            }

            /// @brief Use indices K to select data
            /// @tparam K indices
            /// @return the data at K
            CPIE_EXP_TENSOR_KS_GET_DECLARE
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

    } // namespace views

    template <concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1, typename _BinaryOp>
    constexpr auto x_binary(const _TensorLike0 &t0, const _TensorLike1 &t1, _BinaryOp binaryF)
    {
        return views::binary(t0, t1, binaryF);
    }

    template <template <typename> class _TBinaryOp, concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1>
    constexpr auto x_binary(const _TensorLike0 &t0, const _TensorLike1 &t1)
    {
        return x_binary(t0, t1, _TBinaryOp<std::common_type_t<value_type_t<_TensorLike0>, value_type_t<_TensorLike1>>>{});
    };

    namespace traits
    {
        template <typename _TensorLike0, typename _TensorLike1, typename _BinaryOp>
        struct is_bijective<binary<_TensorLike0, _TensorLike1, _BinaryOp>> : std::false_type
        {
        };

        CPIE_EXP_TRAITS_DEFINE_KS_T3(binary, _TensorLike0, _TensorLike1, _BinaryOp, binary)

    } // namespace traits

    namespace operators::pipes
    {
        namespace details
        {
            template <template <typename> class _TBinaryOp, concepts::PieTensorLike _TensorLike1>
            struct dummpy_x_binaryT
            {
                const _TensorLike1 &another;
                template <concepts::PieTensorLike _TensorLike0>
                _NODISCARD constexpr auto operator()(const _TensorLike0 &v)
                {
                    return cpie::mpl::x_binary<_TBinaryOp>(v, another);
                }
            };

            template <typename _BinaryOp, concepts::PieTensorLike _TensorLike1>
            struct dummpy_x_binaryFT
            {
                const _TensorLike1 &another;
                _BinaryOp bop;
                template <concepts::PieTensorLike _TensorLike0>
                _NODISCARD constexpr auto operator()(const _TensorLike0 &v)
                {
                    return cpie::mpl::x_binary(v, another, bop);
                }
            };
        } // namespace details

        template <template <typename> class _TBinaryOp, concepts::PieTensorLike _TensorLike1>
        _NODISCARD constexpr auto x_binary(const _TensorLike1 &v)
        {
            return details::dummpy_x_binaryT<_TBinaryOp, _TensorLike1>{v};
        }

        template <template <typename> class _TBinaryOp, concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1>
        _NODISCARD constexpr auto operator|(const _TensorLike0 &v, details::dummpy_x_binaryT<_TBinaryOp, _TensorLike1> dummy)
        {
            return dummy.template operator()(v);
        }

        template <typename _BinaryOp, concepts::PieTensorLike _TensorLike1>
        _NODISCARD constexpr auto x_binary(const _TensorLike1 &v, _BinaryOp bop)
        {
            return details::dummpy_x_binaryFT<_BinaryOp, _TensorLike1>{v, bop};
        }

        template <typename _BinaryOp, concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1>
        _NODISCARD constexpr auto operator|(const _TensorLike0 &v, details::dummpy_x_binaryFT<_BinaryOp, _TensorLike1> dummy)
        {
            return dummy.template operator()(v);
        }

    } // namespace operators::pipes
} // namespace cpie::mpl