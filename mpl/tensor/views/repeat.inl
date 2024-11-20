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
            using value_type = value_type_t<T>;
            using shape = shape_idx::repeat_axis_t<src_shape, Repeats, _AXIS>::type;

            constexpr explicit repeat_view(T &v) : _value{v}
            {
            }

            /// @brief Get use a flattened linear address K
            /// @tparam K  to get
            /// @return the data at K
            CPIE_VIEW_TENSOR_K_GET_DECLARE
            {
                using _sel = shape_idx::map_linear_2_select_t<shape, K>;
                // using sel = shape_idx::flip_t<shape, _sel, AxisSelect>;
                // return cpie::mpl::get<sel>(_value);
            }

            /// @brief Use indices K to select data
            /// @tparam K indices
            /// @return the data at K
            CPIE_VIEW_TENSOR_KS_GET_DECLARE
            {
                // using sel = shape_idx::flip_t<shape, shape_idx::select<K...>, AxisSelect>;
                // return cpie::mpl::get<sel>(_value);
            }

            /// @brief Set use a flattened linear address K
            /// @tparam K  to get
            CPIE_VIEW_TENSOR_K_SET_DECLARE
            {
                // using _sel = shape_idx::map_linear_2_select_t<shape, K>;
                // using sel = shape_idx::flip_t<shape, _sel, AxisSelect>;
                // cpie::mpl::set<sel>(_value, v);
            }

            /// @brief Use indices K to select data
            /// @tparam K indices
            CPIE_VIEW_TENSOR_KS_SET_DECLARE
            {
                // using sel = shape_idx::flip_t<shape, shape_idx::select<K...>, AxisSelect>;
                // cpie::mpl::set<sel>(_value, v);
            }

        private:
            T &_value;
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
}