#include "VIEW_DEFINATION.HXX"

namespace cpie::mpl
{
    namespace views
    {
        template <typename T, typename Repeats, t_normalized_axis _AXIS>
        class repeat_view
        {
            using src_shape = dimension_t<T>;

        public:
            using refer_type = std::conditional_t<concepts::PieView<T>, T, std::add_lvalue_reference_t<T>>;
            using value_type = value_type_t<T>;
            using shape = shape_idx::repeat_axis_t<src_shape, Repeats, _AXIS>;

            constexpr explicit repeat_view(refer_type v) : _ref{v}
            {
            }

            /// @brief Get use a flattened linear address K
            /// @tparam K  to get
            /// @return the data at K
            CPIE_VIEW_TENSOR_K_GET_DECLARE
            {
                using sel = shape_idx::map_linear_2_select_t<shape, K>;
                using mapping_sel = shape_idx::repeat_axis_mapping_t<src_shape, sel, Repeats, _AXIS>;
                return cpie::mpl::get<mapping_sel>(_ref);
            }

            /// @brief Use indices K to select data
            /// @tparam K indices
            /// @return the data at K
            CPIE_VIEW_TENSOR_KS_GET_DECLARE
            {
                using sel = shape_idx::select<K...>;
                using mapping_sel = shape_idx::repeat_axis_mapping_t<src_shape, sel, Repeats, _AXIS>;
                return cpie::mpl::get<mapping_sel>(_ref);
            }

            /// @brief Set use a flattened linear address K
            /// @tparam K  to get
            CPIE_VIEW_TENSOR_K_SET_DECLARE
            {
                using sel = shape_idx::map_linear_2_select_t<shape, K>;
                using mapping_sel = shape_idx::repeat_axis_mapping_t<src_shape, sel, Repeats, _AXIS>;
                cpie::mpl::set<mapping_sel>(_ref, v);
            }

            /// @brief Use indices K to select data
            /// @tparam K indices
            CPIE_VIEW_TENSOR_KS_SET_DECLARE
            {
                using sel = shape_idx::select<K...>;
                using mapping_sel = shape_idx::repeat_axis_mapping_t<src_shape, sel, Repeats, _AXIS>;
                cpie::mpl::set<mapping_sel>(_ref, v);
            }

        private:
            refer_type _ref;
        };

        template <typename T, typename Repeats, t_normalized_axis _AXIS>
        class const_repeat_view
        {
            using ref_type = repeat_view<const T, Repeats, _AXIS>;

        public:
            using value_type = ref_type::value_type;
            using shape = ref_type::shape;
            constexpr explicit const_repeat_view(const T &v) : _ref(v)
            {
            }

            CPIE_VIEW_CONST_CLS_GET_DEFINE(_ref)

        private:
            ref_type _ref;
        };

    } // namespace views

    template <t_normalized_axis A, typename R, typename T>
    _NODISCARD constexpr auto v_repeat(T &&v)
    {
        using NoRefer = std::remove_reference_t<T>;
        using shape = dimension_t<T>;
        using Repeats = std::conditional_t<R::size() == 1, shape_idx::repeat_t<shape_idx::front_v<R>, shape_idx::nth_v<shape, A>>, R>;
        return views::repeat_view<NoRefer, Repeats, A>(std::forward<T>(v));
    }

    template <t_axis A, typename R, typename T>
    _NODISCARD constexpr auto v_Repeat(T &&v)
    {
        using shape = dimension_t<T>;
        return v_repeat<shape_idx::axis_v<shape, A>, R>(std::forward<T>(v));
    }

    template <t_normalized_axis A, size_t... R, typename T>
    _NODISCARD constexpr auto v_repeat(T &&v)
    {
        using Repeats = idx_seq::idx_sequence<size_t, R...>;
        return v_repeat<A, Repeats>(std::forward<T>(v));
    }

    template <t_axis A, size_t... R, typename T>
    _NODISCARD constexpr auto v_Repeat(T &&v)
    {
        using shape = dimension_t<T>;
        return v_repeat<shape_idx::axis_v<shape, A>, R...>(std::forward<T>(v));
    }

    template <t_normalized_axis A, typename R, typename T>
    _NODISCARD constexpr auto x_repeat(T &&v)
    {
        using NoRefer = std::remove_reference_t<T>;
        using shape = dimension_t<T>;
        using Repeats = std::conditional_t<R::size() == 1, shape_idx::repeat_t<shape_idx::front_v<R>, shape_idx::nth_v<shape, A>>, R>;
        return views::const_repeat_view<NoRefer, Repeats, A>(std::forward<T>(v));
    }

    template <t_axis A, typename R, typename T>
    _NODISCARD constexpr auto x_Repeat(T &&v)
    {
        using shape = dimension_t<T>;
        return x_repeat<shape_idx::axis_v<shape, A>, R>(std::forward<T>(v));
    }

    template <t_normalized_axis A, size_t... R, typename T>
    _NODISCARD constexpr auto x_repeat(T &&v)
    {
        using Repeats = idx_seq::idx_sequence<size_t, R...>;
        return x_repeat<A, Repeats>(std::forward<T>(v));
    }

    template <t_axis A, size_t... R, typename T>
    _NODISCARD constexpr auto x_Repeat(T &&v)
    {
        using shape = dimension_t<T>;
        return x_repeat<shape_idx::axis_v<shape, A>, R...>(std::forward<T>(v));
    }

    namespace traits
    {
        template <typename T, typename Repeats, t_normalized_axis _AXIS>
        struct is_bijective<repeat_view<T, Repeats, _AXIS>> : std::false_type
        {
        };

        template <typename T, typename Repeats, t_normalized_axis _AXIS>
        struct is_bijective<const_repeat_view<T, Repeats, _AXIS>> : std::false_type
        {
        };

        template <typename T, typename Repeats, t_normalized_axis _AXIS>
        struct is_contiguous<repeat_view<T, Repeats, _AXIS>> : std::false_type
        {
        };

        template <typename T, typename Repeats, t_normalized_axis _AXIS>
        struct is_contiguous<const_repeat_view<T, Repeats, _AXIS>> : std::false_type
        {
        };

        CPIE_VIEW_TRAITS_DEFINE_KS(
            CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS3(repeat_view, CPIE_MACRO_TEMPLATE_ARGS1(T), CPIE_MACRO_TEMPLATE_ARGS1(Repeats), CPIE_MACRO_TEMPLATE_ARGS1(_AXIS)),
            CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CONST_CLS3(repeat_view, CPIE_MACRO_TEMPLATE_ARGS1(T), CPIE_MACRO_TEMPLATE_ARGS1(Repeats), CPIE_MACRO_TEMPLATE_ARGS1(_AXIS)),
            CPIE_MACRO_ARG(CPIE_MACRO_TEMPLATE_ARGS_DEC1(T), CPIE_MACRO_TEMPLATE_ARGS_DEC1(Repeats), CPIE_MACRO_TEMPLATE_NONTYPE_ARGS_DEC1(t_normalized_axis, _AXIS)),
            repeat)
    } // namespace traits

    namespace operators::pipes
    {
        CPIE_MPL_PIPES_DEF_XV_O1_WITH_TARGS(repeat,
                                            CPIE_MACRO_ARG(t_normalized_axis A, typename R), CPIE_MACRO_ARG(A, R),
                                            CPIE_MACRO_ARG(t_normalized_axis A, size_t... R), CPIE_MACRO_ARG(A, R...))

        CPIE_MPL_PIPES_DEF_XV_O1_WITH_TARGS(Repeat,
                                            CPIE_MACRO_ARG(t_axis A, typename R), CPIE_MACRO_ARG(A, R),
                                            CPIE_MACRO_ARG(t_axis A, size_t... R), CPIE_MACRO_ARG(A, R...))
    } // namespace name
}