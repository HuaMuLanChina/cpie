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

        template <concepts::PieTensorLike T0, concepts::PieTensorLike T1, t_normalized_axis _AXIS>
        class concatenate
        {
        private:
            using shape0 = dimension_t<T0>;
            using shape1 = dimension_t<T1>;

        public:
            using refer_type0 = std::conditional_t<concepts::PieView<T0>, T0, std::add_lvalue_reference_t<T0>>;
            using refer_type1 = std::conditional_t<concepts::PieView<T1>, T1, std::add_lvalue_reference_t<T1>>;
            using value_type = std::common_type_t<value_type_t<T0>, value_type_t<T1>>;
            using shape = concatenate_result_shape_t<T0, T1, _AXIS>;
            constexpr explicit concatenate(refer_type0 v0, refer_type1 v1) : _ref0{v0}, _ref1{v1}
            {
            }

            /// @brief Get use a flattened linear address K
            /// @tparam K  to get
            /// @return the data at K
            CPIE_VIEW_TENSOR_K_GET_DECLARE
            {
                using sel = shape_idx::map_linear_2_select_t<shape, K>;
                if constexpr (shape_idx::nth_t<sel, _AXIS>::value < shape_idx::nth_t<shape0, _AXIS>::value)
                    return cpie::mpl::get<sel>(_ref0);
                else
                    return cpie::mpl::get<shape_idx::set_nth_t<sel, _AXIS, shape_idx::nth_t<sel, _AXIS>::value - shape_idx::nth_t<shape0, _AXIS>::value>>(_ref1);
            }

            /// @brief Get use a flattened linear address K
            /// @tparam K  to get
            /// @return the data at K
            CPIE_VIEW_TENSOR_KS_GET_DECLARE
            {
                using sel = shape_idx::select<K...>;
                if constexpr (shape_idx::nth_t<sel, _AXIS>::value < shape_idx::nth_t<shape0, _AXIS>::value)
                    return cpie::mpl::get<K...>(_ref0);
                else
                    return cpie::mpl::get<shape_idx::set_nth_t<sel, _AXIS, shape_idx::nth_t<sel, _AXIS>::value - shape_idx::nth_t<shape0, _AXIS>::value>>(_ref1);
            }

            /// @brief Set use a flattened linear address K
            /// @tparam K  to get
            CPIE_VIEW_TENSOR_K_SET_DECLARE
            {
                using sel = shape_idx::map_linear_2_select_t<shape, K>;
                if constexpr (shape_idx::nth_t<sel, _AXIS>::value < shape_idx::nth_t<shape0, _AXIS>::value)
                    cpie::mpl::set<sel>(_ref0, v);
                else
                    cpie::mpl::set<shape_idx::set_nth_t<sel, _AXIS, shape_idx::nth_t<sel, _AXIS>::value - shape_idx::nth_t<shape0, _AXIS>::value>>(_ref1, v);
            }

            /// @brief Use indices K to select data
            /// @tparam K indices
            CPIE_VIEW_TENSOR_KS_SET_DECLARE
            {
                using sel = shape_idx::select<K...>;
                if constexpr (shape_idx::nth_t<sel, _AXIS>::value < shape_idx::nth_t<shape0, _AXIS>::value)
                    cpie::mpl::set<K...>(_ref0, v);
                else
                    cpie::mpl::set<shape_idx::set_nth_t<sel, _AXIS, shape_idx::nth_t<sel, _AXIS>::value - shape_idx::nth_t<shape0, _AXIS>::value>>(_ref1, v);
            }

        private:
            refer_type0 _ref0;
            refer_type1 _ref1;
        };

        template <concepts::PieTensorLike T0, concepts::PieTensorLike T1, t_normalized_axis _AXIS>
        class const_concatenate
        {
        private:
            using ref_type = concatenate<const T0, const T1, _AXIS>;

        public:
            using value_type = ref_type::value_type;
            using shape = ref_type::shape;
            constexpr explicit const_concatenate(const T0 &v0, const T1 &v1) : _ref(v0, v1)
            {
            }

            CPIE_VIEW_CONST_CLS_GET_DEFINE(_ref)

        private:
            concatenate<const T0, const T1, _AXIS> _ref;
        };

    } // namespace views

    template <t_normalized_axis _AXIS, typename T0, typename T1>
    _NODISCARD constexpr auto v_concat(T0 &&v0, T1 &&v1)
    {
        using NoRefer0 = std::remove_reference_t<T0>;
        using NoRefer1 = std::remove_reference_t<T1>;
        return views::concatenate<NoRefer0, NoRefer1, _AXIS>(std::forward<T0>(v0), std::forward<T1>(v1));
    }

    template <t_normalized_axis _AXIS, typename T0, typename T1>
    _NODISCARD constexpr auto x_concat(T0 &&v0, T1 &&v1)
    {
        using NoRefer0 = std::remove_reference_t<T0>;
        using NoRefer1 = std::remove_reference_t<T1>;
        return views::const_concatenate<NoRefer0, NoRefer1, _AXIS>(std::forward<T0>(v0), std::forward<T1>(v1));
    }

    template <t_axis _AXIS, typename T0, typename T1>
    constexpr auto v_Concat(T0 &&v0, T1 &&v1)
    {
        return v_concat<shape_idx::axis_v<dimension_t<T0>, _AXIS>>(std::forward<T0>(v0), std::forward<T1>(v1));
    }

    template <t_axis _AXIS, typename T0, typename T1>
    constexpr auto x_Concat(T0 &&v0, T1 &&v1)
    {
        return x_concat<shape_idx::axis_v<dimension_t<T0>, _AXIS>>(std::forward<T0>(v0), std::forward<T1>(v1));
    }

    namespace traits
    {
        // using namespace views;
        template <typename T0, typename T1, size_t _AXIS>
        struct is_bijective<concatenate<T0, T1, _AXIS>> : std::bool_constant<is_bijective_v<T0> && is_bijective_v<T1>>
        {
        };

        template <typename T0, typename T1, size_t _AXIS>
        struct is_bijective<const_concatenate<T0, T1, _AXIS>> : std::bool_constant<is_bijective_v<T0> && is_bijective_v<T1>>
        {
        };

        template <typename T0, typename T1, size_t _AXIS>
        struct is_contiguous<concatenate<T0, T1, _AXIS>> : std::false_type
        {
        };

        template <typename T0, typename T1, size_t _AXIS>
        struct is_contiguous<const_concatenate<T0, T1, _AXIS>> : std::false_type
        {
        };

        CPIE_VIEW_TRAITS_DEFINE_KS(
            CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS3(concatenate, CPIE_MACRO_TEMPLATE_ARGS1(T0), CPIE_MACRO_TEMPLATE_ARGS1(T1), CPIE_MACRO_TEMPLATE_ARGS1(_AXIS)),
            CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CONST_CLS3(concatenate, CPIE_MACRO_TEMPLATE_ARGS1(T0), CPIE_MACRO_TEMPLATE_ARGS1(T1), CPIE_MACRO_TEMPLATE_ARGS1(_AXIS)),
            CPIE_MACRO_ARG(CPIE_MACRO_TEMPLATE_ARGS_DEC1(T0), CPIE_MACRO_TEMPLATE_ARGS_DEC1(T1), CPIE_MACRO_TEMPLATE_NONTYPE_ARGS_DEC1(size_t, _AXIS)),
            concat)

    } // namespace traits

    namespace operators::pipes
    {
        namespace details
        {
            template <t_normalized_axis _AXIS, typename T1>
            struct dummpy_v_concatT
            {
                using rhs_refer_type = std::conditional_t<concepts::PieView<T1>, T1, std::add_lvalue_reference_t<T1>>;
                rhs_refer_type rhs;
                template <typename T0>
                _NODISCARD constexpr auto operator()(T0 &&v)
                {
                    return cpie::mpl::v_concat<_AXIS>(std::forward<T0>(v), rhs);
                }
            };

            template <t_normalized_axis _AXIS, typename T1>
            struct dummpy_x_concatT
            {
                using rhs_refer_type = std::conditional_t<concepts::PieView<T1>, std::add_const_t<T1>, std::add_lvalue_reference_t<std::add_const_t<T1>>>;
                rhs_refer_type rhs;
                template <typename T0>
                _NODISCARD constexpr auto operator()(T0 &&v)
                {
                    return cpie::mpl::x_concat<_AXIS>(std::forward<T0>(v), rhs);
                }
            };

            template <t_axis _AXIS, typename T1>
            struct dummpy_v_ConcatT
            {
                using rhs_refer_type = std::conditional_t<concepts::PieView<T1>, T1, std::add_lvalue_reference_t<T1>>;
                rhs_refer_type rhs;
                template <typename T0>
                _NODISCARD constexpr auto operator()(T0 &&v)
                {
                    return cpie::mpl::v_Concat<_AXIS>(std::forward<T0>(v), rhs);
                }
            };

            template <t_axis _AXIS, typename T1>
            struct dummpy_x_ConcatT
            {
                using rhs_refer_type = std::conditional_t<concepts::PieView<T1>, std::add_const_t<T1>, std::add_lvalue_reference_t<std::add_const_t<T1>>>;
                rhs_refer_type rhs;
                template <typename T0>
                _NODISCARD constexpr auto operator()(T0 &&v)
                {
                    return cpie::mpl::x_Concat<_AXIS>(std::forward<T0>(v), rhs);
                }
            };
        } // namespace details

        template <t_normalized_axis _AXIS, typename T1>
        _NODISCARD constexpr auto v_concat(T1 &&rhs)
        {
            using NoRefer = std::remove_reference_t<T1>;
            return details::dummpy_v_concatT<_AXIS, NoRefer>{std::forward<T1>(rhs)};
        }

        template <t_normalized_axis _AXIS, typename T0, typename T1>
        constexpr auto operator|(T0 &&v, details::dummpy_v_concatT<_AXIS, T1> dummy)
        {
            return dummy.template operator()(std::forward<T0>(v));
        }

        template <t_normalized_axis _AXIS, typename T1>
        _NODISCARD constexpr auto x_concat(T1 &&rhs)
        {
            using NoRefer = std::remove_reference_t<T1>;
            return details::dummpy_x_concatT<_AXIS, NoRefer>{std::forward<T1>(rhs)};
        }

        template <t_normalized_axis _AXIS, typename T0, typename T1>
        constexpr auto operator|(T0 &&v, details::dummpy_x_concatT<_AXIS, T1> dummy)
        {
            return dummy.template operator()(std::forward<T0>(v));
        }

        template <t_axis _AXIS, typename T1>
        _NODISCARD constexpr auto v_Concat(T1 &&rhs)
        {
            using NoRefer = std::remove_reference_t<T1>;
            return details::dummpy_v_ConcatT<_AXIS, NoRefer>{std::forward<T1>(rhs)};
        }

        template <t_axis _AXIS, typename T0, typename T1>
        constexpr auto operator|(T0 &&v, details::dummpy_v_ConcatT<_AXIS, T1> dummy)
        {
            return dummy.template operator()(std::forward<T0>(v));
        }

        template <t_axis _AXIS, typename T1>
        _NODISCARD constexpr auto x_Concat(T1 &&rhs)
        {
            using NoRefer = std::remove_reference_t<T1>;
            return details::dummpy_x_ConcatT<_AXIS, NoRefer>{std::forward<T1>(rhs)};
        }

        template <t_axis _AXIS, typename T0, typename T1>
        constexpr auto operator|(T0 &&v, details::dummpy_x_ConcatT<_AXIS, T1> dummy)
        {
            return dummy.template operator()(std::forward<T0>(v));
        }

    } // namespace operators::pipes
} // namespace cpie::mpl
