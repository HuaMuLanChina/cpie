#include "VIEW_DEFINATION.HXX"

namespace cpie::mpl
{
    namespace views
    {
        namespace details
        {
            template <typename _T0, typename _T1, size_t _AXIS>
            struct concatenate_result_shapeT
            {
                using d0 = dimension_t<_T0>;
                using d1 = dimension_t<_T1>;
                using type = shape_idx::set_nth_t<d0, _AXIS, shape_idx::nth_t<d0, _AXIS>::value + shape_idx::nth_t<d1, _AXIS>::value>;
            };

        } // namespace details

        template <concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1, t_normalized_axis _AXIS>
        class concatenate
        {
        private:
            using shape0 = dimension_t<_TensorLike0>;
            using shape1 = dimension_t<_TensorLike1>;

        public:
            using value_type = std::common_type_t<value_type_t<_TensorLike0>, value_type_t<_TensorLike1>>;
            using shape = concatenate_result_shape_t<_TensorLike0, _TensorLike1, _AXIS>;
            constexpr explicit concatenate(_TensorLike0 &v0, _TensorLike1 &v1) : _value0{v0}, _value1{v1}
            {
            }

            /// @brief Get use a flattened linear address K
            /// @tparam K  to get
            /// @return the data at K
            CPIE_VIEW_TENSOR_K_GET_DECLARE
            {
                using sel = shape_idx::map_linear_2_select_t<shape, K>;
                if constexpr (shape_idx::nth_t<sel, _AXIS>::value < shape_idx::nth_t<shape0, _AXIS>::value)
                    return cpie::mpl::get<sel>(_value0);
                else
                    return cpie::mpl::get<shape_idx::set_nth_t<sel, _AXIS, shape_idx::nth_t<sel, _AXIS>::value - shape_idx::nth_t<shape0, _AXIS>::value>>(_value1);
            }

            /// @brief Get use a flattened linear address K
            /// @tparam K  to get
            /// @return the data at K
            CPIE_VIEW_TENSOR_KS_GET_DECLARE
            {
                using sel = shape_idx::select<K...>;
                if constexpr (shape_idx::nth_t<sel, _AXIS>::value < shape_idx::nth_t<shape0, _AXIS>::value)
                    return cpie::mpl::get<K...>(_value0);
                else
                    return cpie::mpl::get<shape_idx::set_nth_t<sel, _AXIS, shape_idx::nth_t<sel, _AXIS>::value - shape_idx::nth_t<shape0, _AXIS>::value>>(_value1);
            }

            /// @brief Set use a flattened linear address K
            /// @tparam K  to get
            CPIE_VIEW_TENSOR_K_SET_DECLARE
            {
                using sel = shape_idx::map_linear_2_select_t<shape, K>;
                if constexpr (shape_idx::nth_t<sel, _AXIS>::value < shape_idx::nth_t<shape0, _AXIS>::value)
                    cpie::mpl::set<sel>(_value0, v);
                else
                    cpie::mpl::set<shape_idx::set_nth_t<sel, _AXIS, shape_idx::nth_t<sel, _AXIS>::value - shape_idx::nth_t<shape0, _AXIS>::value>>(_value1, v);
            }

            /// @brief Use indices K to select data
            /// @tparam K indices
            CPIE_VIEW_TENSOR_KS_SET_DECLARE
            {
                using sel = shape_idx::select<K...>;
                if constexpr (shape_idx::nth_t<sel, _AXIS>::value < shape_idx::nth_t<shape0, _AXIS>::value)
                    cpie::mpl::set<K...>(_value0, v);
                else
                    cpie::mpl::set<shape_idx::set_nth_t<sel, _AXIS, shape_idx::nth_t<sel, _AXIS>::value - shape_idx::nth_t<shape0, _AXIS>::value>>(_value1, v);
            }

        private:
            _TensorLike0 &_value0;
            _TensorLike1 &_value1;
        };

        template <concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1, t_normalized_axis _AXIS>
        class const_concatenate
        {
        private:
            using ref_type = concatenate<const _TensorLike0, const _TensorLike1, _AXIS>;

        public:
            using value_type = ref_type::value_type;
            using shape = ref_type::shape;
            constexpr explicit const_concatenate(const _TensorLike0 &v0, const _TensorLike1 &v1) : _ref(v0, v1)
            {
            }

            CPIE_VIEW_CONST_CLS_GET_DEFINE(_ref)

        private:
            concatenate<const _TensorLike0, const _TensorLike1, _AXIS> _ref;
        };

    } // namespace views

    template <t_normalized_axis _AXIS, concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1>
    _NODISCARD constexpr auto v_concat(_TensorLike0 &v0, _TensorLike1 &v1)
    {
        return views::concatenate<_TensorLike0, _TensorLike1, _AXIS>(v0, v1);
    }

    template <t_normalized_axis _AXIS, concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1>
    _NODISCARD constexpr auto x_concat(const _TensorLike0 &v0, const _TensorLike1 &v1)
    {
        return views::const_concatenate<_TensorLike0, _TensorLike1, _AXIS>(v0, v1);
    }

    template <t_axis _AXIS, concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1>
    constexpr auto v_Concat(_TensorLike0 &v0, _TensorLike1 &v1)
    {
        return v_concat<shape_idx::axis_v<dimension_t<_TensorLike0>, _AXIS>>(v0, v1);
    }

    template <t_axis _AXIS, concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1>
    constexpr auto x_Concat(const _TensorLike0 &v0, const _TensorLike1 &v1)
    {
        return x_concat<shape_idx::axis_v<dimension_t<_TensorLike0>, _AXIS>>(v0, v1);
    }

    namespace traits
    {
        // using namespace views;
        template <typename _TensorLike0, typename _TensorLike1, size_t _AXIS>
        struct is_bijective<concatenate<_TensorLike0, _TensorLike1, _AXIS>> : std::bool_constant<is_bijective_v<_TensorLike0> && is_bijective_v<_TensorLike1>>
        {
        };

        template <typename _TensorLike0, typename _TensorLike1, size_t _AXIS>
        struct is_bijective<const_concatenate<_TensorLike0, _TensorLike1, _AXIS>> : std::bool_constant<is_bijective_v<_TensorLike0> && is_bijective_v<_TensorLike1>>
        {
        };

        template <typename _TensorLike0, typename _TensorLike1, size_t _AXIS>
        struct is_contiguous<concatenate<_TensorLike0, _TensorLike1, _AXIS>> : std::false_type
        {
        };

        template <typename _TensorLike0, typename _TensorLike1, size_t _AXIS>
        struct is_contiguous<const_concatenate<_TensorLike0, _TensorLike1, _AXIS>> : std::false_type
        {
        };

        CPIE_VIEW_TRAITS_DEFINE_KS(
            CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS3(concatenate, CPIE_MACRO_TEMPLATE_ARGS1(_TensorLike0), CPIE_MACRO_TEMPLATE_ARGS1(_TensorLike1), CPIE_MACRO_TEMPLATE_ARGS1(_AXIS)),
            CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CONST_CLS3(concatenate, CPIE_MACRO_TEMPLATE_ARGS1(_TensorLike0), CPIE_MACRO_TEMPLATE_ARGS1(_TensorLike1), CPIE_MACRO_TEMPLATE_ARGS1(_AXIS)),
            CPIE_MACRO_ARG(CPIE_MACRO_TEMPLATE_ARGS_DEC1(_TensorLike0), CPIE_MACRO_TEMPLATE_ARGS_DEC1(_TensorLike1), CPIE_MACRO_TEMPLATE_NONTYPE_ARGS_DEC1(size_t, _AXIS)),
            concat)

    } // namespace traits

    namespace operators::pipes
    {
        namespace details
        {
            template <t_normalized_axis _AXIS, concepts::PieTensorLike _TensorLike1>
            struct dummpy_v_concatT
            {
                _TensorLike1 &another;
                template <concepts::PieTensorLike _TensorLike0>
                _NODISCARD constexpr auto operator()(_TensorLike0 &v)
                {
                    return cpie::mpl::v_concat<_AXIS, _TensorLike0, _TensorLike1>(v, another);
                }
            };

            template <t_normalized_axis _AXIS, concepts::PieTensorLike _TensorLike1>
            struct dummpy_x_concatT
            {
                const _TensorLike1 &another;
                template <concepts::PieTensorLike _TensorLike0>
                _NODISCARD constexpr auto operator()(const _TensorLike0 &v)
                {
                    return cpie::mpl::x_concat<_AXIS, _TensorLike0, _TensorLike1>(v, another);
                }
            };

            template <t_axis _AXIS, concepts::PieTensorLike _TensorLike1>
            struct dummpy_v_ConcatT
            {
                _TensorLike1 &another;
                template <concepts::PieTensorLike _TensorLike0>
                _NODISCARD constexpr auto operator()(_TensorLike0 &v)
                {
                    return cpie::mpl::v_Concat<_AXIS, _TensorLike0, _TensorLike1>(v, another);
                }
            };

            template <t_axis _AXIS, concepts::PieTensorLike _TensorLike1>
            struct dummpy_x_ConcatT
            {
                const _TensorLike1 &another;
                template <concepts::PieTensorLike _TensorLike0>
                _NODISCARD constexpr auto operator()(const _TensorLike0 &v)
                {
                    return cpie::mpl::x_Concat<_AXIS, _TensorLike0, _TensorLike1>(v, another);
                }
            };
        } // namespace details

        template <t_normalized_axis _AXIS, concepts::PieTensorLike _TensorLike1>
        _NODISCARD constexpr auto v_concat(_TensorLike1 &another)
        {
            return details::dummpy_v_concatT<_AXIS, _TensorLike1>{another};
        }

        template <t_normalized_axis _AXIS, concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1>
        constexpr auto operator|(_TensorLike0 &v, details::dummpy_v_concatT<_AXIS, _TensorLike1> dummy)
        {
            return dummy.template operator()(v);
        }

        template <t_normalized_axis _AXIS, concepts::PieTensorLike _TensorLike1>
        _NODISCARD constexpr auto x_concat(const _TensorLike1 &another)
        {
            return details::dummpy_x_concatT<_AXIS, _TensorLike1>{another};
        }

        template <t_normalized_axis _AXIS, concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1>
        constexpr auto operator|(const _TensorLike0 &v, details::dummpy_x_concatT<_AXIS, _TensorLike1> dummy)
        {
            return dummy.template operator()(v);
        }

        template <t_axis _AXIS, concepts::PieTensorLike _TensorLike1>
        _NODISCARD constexpr auto v_Concat(_TensorLike1 &another)
        {
            return details::dummpy_v_ConcatT<_AXIS, _TensorLike1>{another};
        }

        template <t_axis _AXIS, concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1>
        constexpr auto operator|(_TensorLike0 &v, details::dummpy_v_ConcatT<_AXIS, _TensorLike1> dummy)
        {
            return dummy.template operator()(v);
        }

        template <t_axis _AXIS, concepts::PieTensorLike _TensorLike1>
        _NODISCARD constexpr auto x_Concat(const _TensorLike1 &another)
        {
            return details::dummpy_x_ConcatT<_AXIS, _TensorLike1>{another};
        }

        template <t_axis _AXIS, concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1>
        constexpr auto operator|(const _TensorLike0 &v, details::dummpy_x_ConcatT<_AXIS, _TensorLike1> dummy)
        {
            return dummy.template operator()(v);
        }

    } // namespace operators::pipes
} // namespace cpie::mpl
