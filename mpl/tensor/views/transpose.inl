#include "mpl/tensor/views/VIEW_DEFINATION.HXX"
#include "mpl/tensor/views/VIEW_PIPES.HXX"

namespace cpie::mpl
{
    namespace views
    {
        template <concepts::PieTensorLike _TensorLike, typename _From, typename _To>
        class transpose
        {
            using original_shape = dimension_t<_TensorLike>;
            using move_axis = shape_idx::moveaxis_t<_From, _To, original_shape::size()>;
            using move_axis_reverse = shape_idx::moveaxis_t<_To, _From, original_shape::size()>;

        public:
            using value_type = value_type_t<_TensorLike>;
            using shape = shape_idx::reorder_t<original_shape, move_axis>;

            constexpr explicit transpose(_TensorLike &t) : _value{t}
            {
            }

            /// @brief Get a coordinate
            /// @tparam K coordinate to get
            /// @return the coordinate
            CPIE_VIEW_TENSOR_K_GET_DECLARE
            {
                using sel = shape_idx::map_linear_2_select_t<shape, K>;
                using orignal_sel = shape_idx::reorder_t<sel, move_axis_reverse>;
                return cpie::mpl::get<shape_idx::map_select_2_linear_v<original_shape, orignal_sel>>(_value);
            }

            /// @brief Get a coordinate
            /// @tparam K coordinate to get
            /// @return the coordinate
            CPIE_VIEW_TENSOR_KS_GET_DECLARE
            {
                using sel = shape_idx::axis_select<K...>;
                using orignal_sel = shape_idx::reorder_t<sel, move_axis_reverse>;
                return cpie::mpl::get<shape_idx::map_select_2_linear_v<original_shape, orignal_sel>>(_value);
            }

            /// @brief Set a coordinate
            /// @tparam K coordinate to set
            CPIE_VIEW_TENSOR_K_SET_DECLARE
            {
                using sel = shape_idx::map_linear_2_select_t<shape, K>;
                using orignal_sel = shape_idx::reorder_t<sel, move_axis_reverse>;
                cpie::mpl::set<shape_idx::map_select_2_linear_v<original_shape, orignal_sel>>(_value, v);
            }

            /// @brief Set a coordinate
            /// @tparam K coordinate to set
            CPIE_VIEW_TENSOR_KS_SET_DECLARE
            {
                using sel = shape_idx::axis_select<K...>;
                using orignal_sel = shape_idx::reorder_t<sel, move_axis_reverse>;
                cpie::mpl::set<shape_idx::map_select_2_linear_v<original_shape, orignal_sel>>(_value, v);
            }

        private:
            _TensorLike &_value;
        };

        template <concepts::PieTensorLike _TensorLike, typename _From, typename _To>
        class const_transpose
        {
            using ref_type = transpose<const _TensorLike, _From, _To>;

        public:
            using value_type = ref_type::value_type;
            using shape = ref_type::shape;

            constexpr explicit const_transpose(const _TensorLike &t) : _ref{t}
            {
            }

            CPIE_VIEW_CONST_CLS_GET_DEFINE(_ref)

        private:
            ref_type _ref;
        };
    } // namespace views

    template <concepts::PieTensorLike _TensorLike>
    constexpr auto v_T(_TensorLike &t)
    {
        using shape = dimension_t<_TensorLike>;
        using F = shape_idx::u_range_to_t<shape::size()>;
        using T = shape_idx::axis_transpose_t<shape::size(), false>;
        return views::transpose<_TensorLike, F, T>(t);
    }

    template <concepts::PieTensorLike _TensorLike>
    constexpr auto v_MT(_TensorLike &t)
    {
        using shape = dimension_t<_TensorLike>;
        using F = shape_idx::u_range_to_t<shape::size()>;
        using T = shape_idx::axis_transpose_t<shape::size(), true>;
        return views::transpose<_TensorLike, F, T>(t);
    }

    template <concepts::PieTensorLike _TensorLike>
    constexpr auto x_T(const _TensorLike &t)
    {
        using shape = dimension_t<_TensorLike>;
        using F = shape_idx::u_range_to_t<shape::size()>;
        using T = shape_idx::axis_transpose_t<shape::size(), false>;
        return views::const_transpose<_TensorLike, F, T>(t);
    }

    template <concepts::PieTensorLike _TensorLike>
    constexpr auto x_MT(const _TensorLike &t)
    {
        using shape = dimension_t<_TensorLike>;
        using F = shape_idx::u_range_to_t<shape::size()>;
        using T = shape_idx::axis_transpose_t<shape::size(), true>;
        return views::const_transpose<_TensorLike, F, T>(t);
    }

    //------------------------------moveaxis------------------------------
    template <concepts::PieAxisSelect _From, concepts::PieAxisSelect _To, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto v_moveaxis(_TensorLike &v)
    {
        return views::transpose<_TensorLike, _From, _To>(v);
    }

    template <concepts::PieAxisAselect _From, concepts::PieAxisAselect _To, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto v_moveaxis(_TensorLike &v)
    {
        using F = shape_idx::normalize_axis_selection_t<_From, _TensorLike::size()>;
        using T = shape_idx::normalize_axis_selection_t<_To, _TensorLike::size()>;
        return views::transpose<_TensorLike, F, T>(v);
    }

    template <concepts::PieAxisSelect _From, concepts::PieAxisSelect _To, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto x_moveaxis(const _TensorLike &v)
    {
        return views::const_transpose<_TensorLike, _From, _To>(v);
    }

    template <concepts::PieAxisAselect _From, concepts::PieAxisAselect _To, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto x_moveaxis(const _TensorLike &v)
    {
        using F = shape_idx::normalize_axis_selection_t<_From, _TensorLike::size()>;
        using T = shape_idx::normalize_axis_selection_t<_To, _TensorLike::size()>;
        return views::const_transpose<_TensorLike, F, T>(v);
    }

    //------------------------------swap_axis------------------------------

    template <t_normalized_axis A0, t_normalized_axis A1, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto v_swap_axis(_TensorLike &v)
    {
        using F = shape_idx::u_range_to_t<dimension_t<_TensorLike>::size()>;
        using T = shape_idx::swap_t<F, A0, A1>;
        return views::transpose<_TensorLike, F, T>(v);
    };

    template <t_normalized_axis A0, t_normalized_axis A1, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto x_swap_axis(const _TensorLike &v)
    {
        using F = shape_idx::u_range_to_t<dimension_t<_TensorLike>::size()>;
        using T = shape_idx::swap_t<F, A0, A1>;
        return views::const_transpose<_TensorLike, F, T>(v);
    };

    namespace traits
    {
        // using namespace views;

        template <typename _TensorLike, typename _From, typename _To>
        struct is_bijective<transpose<_TensorLike, _From, _To>> : std::true_type
        {
        };

        template <typename _TensorLike, typename _From, typename _To>
        struct is_bijective<const_transpose<_TensorLike, _From, _To>> : std::true_type
        {
        };

        template <typename _TensorLike, typename _From, typename _To>
        struct is_contiguous<transpose<_TensorLike, _From, _To>> : std::false_type
        {
        };

        template <typename _TensorLike, typename _From, typename _To>
        struct is_contiguous<const_transpose<_TensorLike, _From, _To>> : std::false_type
        {
        };

        CPIE_VIEW_TRAITS_DEFINE_KS_T3(transpose, _TensorLike, _From, _To, transpose)
    } // namespace traits

    namespace pipes
    {
        CPIE_VIEWS_PIPES_DEF_XV(T, concepts::PieTensorLike T, T)

        CPIE_VIEWS_PIPES_DEF_XV(MT, concepts::PieTensorLike T, T)

        CPIE_VIEWS_PIPES_DEF_XV_O1(moveaxis,
                                   CPIE_MACRO_ARG(concepts::PieAxisSelect _From, concepts::PieAxisSelect _To, concepts::PieTensorLike T),
                                   CPIE_MACRO_ARG(_From, _To, T),
                                   CPIE_MACRO_ARG(concepts::PieAxisAselect _From, concepts::PieAxisAselect _To, concepts::PieTensorLike T),
                                   CPIE_MACRO_ARG(_From, _To, T))

    } // namespace pipes

}