#include "VIEW_DEFINATION.HXX"

namespace cpie
{
    namespace views
    {
        namespace details
        {
            template <typename _T, typename _Another, size_t _AXIS>
            struct concatenate_result_shapeT
            {
                using d0 = dimension_t<_T>;
                using d1 = dimension_t<_Another>;
                using type = shape_idx::set_nth_t<d0, _AXIS, shape_idx::nth_t<d0, _AXIS>::value + shape_idx::nth_t<d1, _AXIS>::value>;
            };

        } // namespace details

        template <concepts::PieTensorLike T, concepts::PieTensorLike Another, t_normalized_axis _AXIS>
        class concatenate
        {
        private:
            using shape0 = dimension_t<T>;
            using shape1 = dimension_t<Another>;

        public:
            using refer_type0 = std::conditional_t<concepts::PieView<T>, T, std::add_lvalue_reference_t<T>>;
            using refer_type1 = std::conditional_t<concepts::PieView<Another>, Another, std::add_lvalue_reference_t<Another>>;
            using value_type = std::common_type_t<value_type_t<T>, value_type_t<Another>>;
            using shape = concatenate_result_shape_t<T, Another, _AXIS>;

            CPIE_VIEW_CLS_CONSTRUCTOR_DEFINE_T2(concatenate, T, Another, _ref0, _ref1)

            /// @brief Get use a flattened linear address K
            /// @tparam K  to get
            /// @return the data at K
            CPIE_VIEW_TENSOR_K_GET_DECLARE
            {
                using sel = shape_idx::map_linear_2_select_t<shape, K>;
                if constexpr (shape_idx::nth_t<sel, _AXIS>::value < shape_idx::nth_t<shape0, _AXIS>::value)
                    return cpie::get<sel>(_ref0);
                else
                    return cpie::get<shape_idx::set_nth_t<sel, _AXIS, shape_idx::nth_t<sel, _AXIS>::value - shape_idx::nth_t<shape0, _AXIS>::value>>(_ref1);
            }

            /// @brief Get use a flattened linear address K
            /// @tparam K  to get
            /// @return the data at K
            CPIE_VIEW_TENSOR_KS_GET_DECLARE
            {
                using sel = shape_idx::select<K...>;
                if constexpr (shape_idx::nth_t<sel, _AXIS>::value < shape_idx::nth_t<shape0, _AXIS>::value)
                    return cpie::get<K...>(_ref0);
                else
                    return cpie::get<shape_idx::set_nth_t<sel, _AXIS, shape_idx::nth_t<sel, _AXIS>::value - shape_idx::nth_t<shape0, _AXIS>::value>>(_ref1);
            }

            /// @brief Set use a flattened linear address K
            /// @tparam K  to get
            CPIE_VIEW_TENSOR_K_SET_DECLARE
            {
                using sel = shape_idx::map_linear_2_select_t<shape, K>;
                if constexpr (shape_idx::nth_t<sel, _AXIS>::value < shape_idx::nth_t<shape0, _AXIS>::value)
                    cpie::set<sel>(_ref0, v);
                else
                    cpie::set<shape_idx::set_nth_t<sel, _AXIS, shape_idx::nth_t<sel, _AXIS>::value - shape_idx::nth_t<shape0, _AXIS>::value>>(_ref1, v);
            }

            /// @brief Use indices K to select data
            /// @tparam K indices
            CPIE_VIEW_TENSOR_KS_SET_DECLARE
            {
                using sel = shape_idx::select<K...>;
                if constexpr (shape_idx::nth_t<sel, _AXIS>::value < shape_idx::nth_t<shape0, _AXIS>::value)
                    cpie::set<K...>(_ref0, v);
                else
                    cpie::set<shape_idx::set_nth_t<sel, _AXIS, shape_idx::nth_t<sel, _AXIS>::value - shape_idx::nth_t<shape0, _AXIS>::value>>(_ref1, v);
            }

        private:
            refer_type0 _ref0;
            refer_type1 _ref1;
        };

        template <concepts::PieTensorLike T, concepts::PieTensorLike Another, t_normalized_axis _AXIS>
        class const_concatenate
        {
        public:
            using ref_type = concatenate<const T, const Another, _AXIS>;
            using value_type = ref_type::value_type;
            using shape = ref_type::shape;

            CPIE_VIEW_CONST_CLS_CONSTRUCTOR_DEFINE_T2(concatenate, T, Another, _ref)

            CPIE_VIEW_CONST_CLS_GET_DEFINE(_ref)

        private:
            concatenate<const T, const Another, _AXIS> _ref;
        };

    } // namespace views

    template <t_normalized_axis _AXIS, typename T, typename Another>
    _NODISCARD constexpr auto v_concat(T &&v0, Another &&v1)
    {
        using NoRefer0 = std::remove_reference_t<T>;
        using NoRefer1 = std::remove_reference_t<Another>;
        return views::concatenate<NoRefer0, NoRefer1, _AXIS>(std::forward<T>(v0), std::forward<Another>(v1));
    }

    template <t_normalized_axis _AXIS, typename T, typename Another>
    _NODISCARD constexpr auto x_concat(T &&v0, Another &&v1)
    {
        using NoRefer0 = std::remove_reference_t<T>;
        using NoRefer1 = std::remove_reference_t<Another>;
        return views::const_concatenate<NoRefer0, NoRefer1, _AXIS>(std::forward<T>(v0), std::forward<Another>(v1));
    }

    template <t_axis _AXIS, typename T, typename Another>
    constexpr auto v_Concat(T &&v0, Another &&v1)
    {
        return v_concat<shape_idx::axis_v<dimension_t<T>, _AXIS>>(std::forward<T>(v0), std::forward<Another>(v1));
    }

    template <t_axis _AXIS, typename T, typename Another>
    constexpr auto x_Concat(T &&v0, Another &&v1)
    {
        return x_concat<shape_idx::axis_v<dimension_t<T>, _AXIS>>(std::forward<T>(v0), std::forward<Another>(v1));
    }

    namespace traits
    {
        // using namespace views;
        template <typename T, typename Another, size_t _AXIS>
        struct is_bijective<concatenate<T, Another, _AXIS>> : std::bool_constant<is_bijective_v<T> && is_bijective_v<Another>>
        {
        };

        template <typename T, typename Another, size_t _AXIS>
        struct is_bijective<const_concatenate<T, Another, _AXIS>> : std::bool_constant<is_bijective_v<T> && is_bijective_v<Another>>
        {
        };

        template <typename T, typename Another, size_t _AXIS>
        struct is_contiguous<concatenate<T, Another, _AXIS>> : std::false_type
        {
        };

        template <typename T, typename Another, size_t _AXIS>
        struct is_contiguous<const_concatenate<T, Another, _AXIS>> : std::false_type
        {
        };

        CPIE_VIEW_TRAITS_DEFINE_KS(
            CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS3(concatenate, CPIE_MACRO_TEMPLATE_ARGS1(T), CPIE_MACRO_TEMPLATE_ARGS1(Another), CPIE_MACRO_TEMPLATE_ARGS1(_AXIS)),
            CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CONST_CLS3(concatenate, CPIE_MACRO_TEMPLATE_ARGS1(T), CPIE_MACRO_TEMPLATE_ARGS1(Another), CPIE_MACRO_TEMPLATE_ARGS1(_AXIS)),
            CPIE_MACRO_ARG(CPIE_MACRO_TEMPLATE_ARGS_DEC1(T), CPIE_MACRO_TEMPLATE_ARGS_DEC1(Another), CPIE_MACRO_TEMPLATE_NONTYPE_ARGS_DEC1(size_t, _AXIS)),
            concat)

    } // namespace traits

    namespace operators::pipes
    {
        namespace details
        {
            template <t_normalized_axis _AXIS, typename Another>
            struct dummpy_v_concatT
            {
                using rhs_refer_type = std::conditional_t<concepts::PieView<Another>, Another, std::add_lvalue_reference_t<Another>>;
                rhs_refer_type rhs;
                template <typename T>
                _NODISCARD constexpr auto operator()(T &&v)
                {
                    return cpie::v_concat<_AXIS>(std::forward<T>(v), rhs);
                }
            };

            template <t_normalized_axis _AXIS, typename Another>
            struct dummpy_x_concatT
            {
                using rhs_refer_type = std::conditional_t<concepts::PieView<Another>, std::add_const_t<Another>, std::add_lvalue_reference_t<std::add_const_t<Another>>>;
                rhs_refer_type rhs;
                template <typename T>
                _NODISCARD constexpr auto operator()(T &&v)
                {
                    return cpie::x_concat<_AXIS>(std::forward<T>(v), rhs);
                }
            };

            template <t_axis _AXIS, typename Another>
            struct dummpy_v_ConcatT
            {
                using rhs_refer_type = std::conditional_t<concepts::PieView<Another>, Another, std::add_lvalue_reference_t<Another>>;
                rhs_refer_type rhs;
                template <typename T>
                _NODISCARD constexpr auto operator()(T &&v)
                {
                    return cpie::v_Concat<_AXIS>(std::forward<T>(v), rhs);
                }
            };

            template <t_axis _AXIS, typename Another>
            struct dummpy_x_ConcatT
            {
                using rhs_refer_type = std::conditional_t<concepts::PieView<Another>, std::add_const_t<Another>, std::add_lvalue_reference_t<std::add_const_t<Another>>>;
                rhs_refer_type rhs;
                template <typename T>
                _NODISCARD constexpr auto operator()(T &&v)
                {
                    return cpie::x_Concat<_AXIS>(std::forward<T>(v), rhs);
                }
            };
        } // namespace details

        template <t_normalized_axis _AXIS, typename Another>
        _NODISCARD constexpr auto v_concat(Another &&rhs)
        {
            using NoRefer = std::remove_reference_t<Another>;
            return details::dummpy_v_concatT<_AXIS, NoRefer>{std::forward<Another>(rhs)};
        }

        template <t_normalized_axis _AXIS, typename T, typename Another>
        constexpr auto operator|(T &&v, details::dummpy_v_concatT<_AXIS, Another> dummy)
        {
            return dummy.template operator()(std::forward<T>(v));
        }

        template <t_normalized_axis _AXIS, typename Another>
        _NODISCARD constexpr auto x_concat(Another &&rhs)
        {
            using NoRefer = std::remove_reference_t<Another>;
            return details::dummpy_x_concatT<_AXIS, NoRefer>{std::forward<Another>(rhs)};
        }

        template <t_normalized_axis _AXIS, typename T, typename Another>
        constexpr auto operator|(T &&v, details::dummpy_x_concatT<_AXIS, Another> dummy)
        {
            return dummy.template operator()(std::forward<T>(v));
        }

        template <t_axis _AXIS, typename Another>
        _NODISCARD constexpr auto v_Concat(Another &&rhs)
        {
            using NoRefer = std::remove_reference_t<Another>;
            return details::dummpy_v_ConcatT<_AXIS, NoRefer>{std::forward<Another>(rhs)};
        }

        template <t_axis _AXIS, typename T, typename Another>
        constexpr auto operator|(T &&v, details::dummpy_v_ConcatT<_AXIS, Another> dummy)
        {
            return dummy.template operator()(std::forward<T>(v));
        }

        template <t_axis _AXIS, typename Another>
        _NODISCARD constexpr auto x_Concat(Another &&rhs)
        {
            using NoRefer = std::remove_reference_t<Another>;
            return details::dummpy_x_ConcatT<_AXIS, NoRefer>{std::forward<Another>(rhs)};
        }

        template <t_axis _AXIS, typename T, typename Another>
        constexpr auto operator|(T &&v, details::dummpy_x_ConcatT<_AXIS, Another> dummy)
        {
            return dummy.template operator()(std::forward<T>(v));
        }

    } // namespace operators::pipes
} // namespace cpie
