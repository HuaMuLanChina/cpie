#include "VIEW_DEFINATION.HXX"

namespace cpie::mpl
{
    namespace views
    {
        template <typename T, typename AxisSelect>
        class flip_view
        {
        public:
            using refer_type = std::conditional_t<concepts::PieView<T>, T, std::add_lvalue_reference_t<T>>;
            using value_type = value_type_t<T>;
            using shape = dimension_t<T>;
            constexpr explicit flip_view(refer_type v) : _ref{v}
            {
            }

            /// @brief Get use a flattened linear address K
            /// @tparam K  to get
            /// @return the data at K
            CPIE_VIEW_TENSOR_K_GET_DECLARE
            {
                using _sel = shape_idx::map_linear_2_select_t<shape, K>;
                using sel = shape_idx::flip_t<shape, _sel, AxisSelect>;
                return cpie::mpl::get<sel>(_ref);
            }

            /// @brief Use indices K to select data
            /// @tparam K indices
            /// @return the data at K
            CPIE_VIEW_TENSOR_KS_GET_DECLARE
            {
                using sel = shape_idx::flip_t<shape, shape_idx::select<K...>, AxisSelect>;
                return cpie::mpl::get<sel>(_ref);
            }

            /// @brief Set use a flattened linear address K
            /// @tparam K  to get
            CPIE_VIEW_TENSOR_K_SET_DECLARE
            {
                using _sel = shape_idx::map_linear_2_select_t<shape, K>;
                using sel = shape_idx::flip_t<shape, _sel, AxisSelect>;
                cpie::mpl::set<sel>(_ref, v);
            }

            /// @brief Use indices K to select data
            /// @tparam K indices
            CPIE_VIEW_TENSOR_KS_SET_DECLARE
            {
                using sel = shape_idx::flip_t<shape, shape_idx::select<K...>, AxisSelect>;
                cpie::mpl::set<sel>(_ref, v);
            }

        private:
            refer_type _ref;
        };

        template <typename T, typename AxisSelect>
        class const_flip_view
        {
            using ref_type = flip_view<const T, AxisSelect>;

        public:
            using value_type = ref_type::value_type;
            using shape = ref_type::shape;
            constexpr explicit const_flip_view(const T &v) : _ref(v)
            {
            }

            CPIE_VIEW_CONST_CLS_GET_DEFINE(_ref)

        private:
            ref_type _ref;
        };

    } // namespace views

    template <concepts::PieAxisSelect AxisSelect, typename T>
    constexpr auto v_flip(T &&v)
    {
        using NoRefer = std::remove_reference_t<T>;
        return views::flip_view<NoRefer, AxisSelect>(std::forward<T>(v));
    }

    template <concepts::PieAxisAselect AxisAselect, typename T>
    _NODISCARD constexpr auto v_Flip(T &&v)
    {
        using axis_select = shape_idx::normalize_axis_selection_t<AxisAselect, dimension_t<T>::size()>;
        return v_flip<axis_select>(std::forward<T>(v));
    }

    template <t_normalized_axis... axis, typename T>
    _NODISCARD constexpr auto v_flip(T &&v)
    {
        using axis_select = std::conditional_t<(sizeof...(axis) > 0), shape_idx::axis_select<axis...>, shape_idx::u_range_to_t<dimension_t<T>::size()>>;
        return v_flip<axis_select>(std::forward<T>(v));
    }

    template <t_axis... axis, typename T>
    _NODISCARD constexpr auto v_Flip(T &&v)
    {
        using axis_aselect = std::conditional_t<(sizeof...(axis) > 0), shape_idx::axis_aselect<axis...>, shape_idx::u_range_to_t<dimension_t<T>::size()>>;
        return v_Flip<axis_aselect>(std::forward<T>(v));
    }

    template <concepts::PieAxisSelect AxisSelect, typename T>
    constexpr auto x_flip(T &&v)
    {
        using NoRefer = std::remove_reference_t<T>;
        return views::const_flip_view<NoRefer, AxisSelect>(std::forward<T>(v));
    }

    template <concepts::PieAxisAselect AxisAselect, typename T>
    _NODISCARD constexpr auto x_Flip(T &&v)
    {
        using axis_select = shape_idx::normalize_axis_selection_t<AxisAselect, dimension_t<T>::size()>;
        return x_flip<axis_select>(std::forward<T>(v));
    }

    template <t_normalized_axis... axis, typename T>
    _NODISCARD constexpr auto x_flip(T &&v)
    {
        using axis_select = std::conditional_t<(sizeof...(axis) > 0), shape_idx::axis_select<axis...>, shape_idx::u_range_to_t<dimension_t<T>::size()>>;
        return x_flip<axis_select>(std::forward<T>(v));
    }

    template <t_axis... axis, typename T>
    _NODISCARD constexpr auto x_Flip(T &&v)
    {
        using axis_aselect = std::conditional_t<(sizeof...(axis) > 0), shape_idx::axis_aselect<axis...>, shape_idx::u_range_to_t<dimension_t<T>::size()>>;
        return x_Flip<axis_aselect>(std::forward<T>(v));
    }

    namespace traits
    {

        template <typename T, typename AxisSelect>
        struct is_bijective<flip_view<T, AxisSelect>> : is_bijective<T>
        {
        };

        template <typename T, typename AxisSelect>
        struct is_bijective<const_flip_view<T, AxisSelect>> : is_bijective<T>
        {
        };

        template <typename T, typename AxisSelect>
        struct is_contiguous<flip_view<T, AxisSelect>> : std::false_type
        {
        };

        template <typename T, typename AxisSelect>
        struct is_contiguous<const_flip_view<T, AxisSelect>> : std::false_type
        {
        };

        CPIE_VIEW_TRAITS_DEFINE_KS_T2(flip_view, T, AxisSelect, flip)

    } // namespace traits

    namespace operators::pipes
    {
        CPIE_MPL_PIPES_DEF_XV_O1_WITH_TARGS(flip,
                                            CPIE_MACRO_ARG(concepts::PieAxisSelect AxisSelect), CPIE_MACRO_ARG(AxisSelect),
                                            CPIE_MACRO_ARG(t_normalized_axis... axis), CPIE_MACRO_ARG(axis...))

        CPIE_MPL_PIPES_DEF_XV_O1_WITH_TARGS(Flip,
                                            CPIE_MACRO_ARG(concepts::PieAxisAselect AxisSelect), CPIE_MACRO_ARG(AxisSelect),
                                            CPIE_MACRO_ARG(t_axis... axis), CPIE_MACRO_ARG(axis...))
    } // namespace operators::pipes
}