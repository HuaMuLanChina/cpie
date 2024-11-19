#include "VIEW_DEFINATION.HXX"
namespace cpie::mpl
{
    namespace views
    {
        template <concepts::PieTensorLike _TensorLike, typename _From, typename _To>
        class moveaxis
        {
            using original_shape = dimension_t<_TensorLike>;
            using move_axis = shape_idx::moveaxis_t<_From, _To, original_shape::size()>;
            using move_axis_reverse = shape_idx::moveaxis_t<_To, _From, original_shape::size()>;

        public:
            using value_type = value_type_t<_TensorLike>;
            using shape = shape_idx::reorder_t<original_shape, move_axis>;

            constexpr explicit moveaxis(_TensorLike &t) : _value{t}
            {
            }

            /// @brief Get a coordinate
            /// @tparam K coordinate to get
            /// @return the coordinate
            CPIE_VIEW_TENSOR_K_GET_DECLARE
            {
                using sel = shape_idx::map_linear_2_select_t<shape, K>;
                using orignal_sel = shape_idx::reorder_t<sel, move_axis_reverse>;
                return cpie::mpl::_get<shape_idx::map_select_2_linear_v<original_shape, orignal_sel>>(_value);
            }

            /// @brief Get a coordinate
            /// @tparam K coordinate to get
            /// @return the coordinate
            CPIE_VIEW_TENSOR_KS_GET_DECLARE
            {
                using sel = shape_idx::axis_select<K...>;
                using orignal_sel = shape_idx::reorder_t<sel, move_axis_reverse>;
                return cpie::mpl::_get<shape_idx::map_select_2_linear_v<original_shape, orignal_sel>>(_value);
            }

            /// @brief Set a coordinate
            /// @tparam K coordinate to set
            CPIE_VIEW_TENSOR_K_SET_DECLARE
            {
                using sel = shape_idx::map_linear_2_select_t<shape, K>;
                using orignal_sel = shape_idx::reorder_t<sel, move_axis_reverse>;
                cpie::mpl::_set<shape_idx::map_select_2_linear_v<original_shape, orignal_sel>>(_value, v);
            }

            /// @brief Set a coordinate
            /// @tparam K coordinate to set
            CPIE_VIEW_TENSOR_KS_SET_DECLARE
            {
                using sel = shape_idx::axis_select<K...>;
                using orignal_sel = shape_idx::reorder_t<sel, move_axis_reverse>;
                cpie::mpl::_set<shape_idx::map_select_2_linear_v<original_shape, orignal_sel>>(_value, v);
            }

        private:
            _TensorLike &_value;
        };

        template <concepts::PieTensorLike _TensorLike, typename _From, typename _To>
        class const_moveaxis
        {
            using ref_type = moveaxis<const _TensorLike, _From, _To>;

        public:
            using value_type = ref_type::value_type;
            using shape = ref_type::shape;

            constexpr explicit const_moveaxis(const _TensorLike &t) : _ref{t}
            {
            }

            CPIE_VIEW_CONST_CLS_GET_DEFINE(_ref)

        private:
            ref_type _ref;
        };
    } // namespace views

    template <concepts::PieAxisSelect _From, concepts::PieAxisSelect _To, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto v_moveaxis(const _TensorLike &v)
    {
        return views::moveaxis<_TensorLike, _From, _To>(v);
    }

    template <concepts::PieAxisAselect _From, concepts::PieAxisAselect _To, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto v_moveaxis(const _TensorLike &v)
    {
        using F = shape_idx::aselect_axis2select_axis_t<_From, _TensorLike::size()>;
        using T = shape_idx::aselect_axis2select_axis_t<_To, _TensorLike::size()>;
        return views::moveaxis<_TensorLike, F, T>(v);
    }

    template <concepts::PieAxisSelect _From, concepts::PieAxisSelect _To, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto x_moveaxis(const _TensorLike &v)
    {
        return views::const_moveaxis<_TensorLike, _From, _To>(v);
    }

    template <concepts::PieAxisAselect _From, concepts::PieAxisAselect _To, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto x_moveaxis(const _TensorLike &v)
    {
        using F = shape_idx::aselect_axis2select_axis_t<_From, _TensorLike::size()>;
        using T = shape_idx::aselect_axis2select_axis_t<_To, _TensorLike::size()>;
        return views::const_moveaxis<_TensorLike, F, T>(v);
    }

    namespace traits
    {

        CPIE_VIEW_TRAITS_DEFINE_KS_T3(moveaxis, _TensorLike, _From, _To, moveaxis)

    } // namespace traits
}