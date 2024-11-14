#include "mpl/tensor/views/VIEW_DEFINATION.HXX"

namespace cpie::mpl
{
    namespace views
    {
        template <concepts::PieTensorLike _TensorLike, bool is_Matrix_T>
        class transpose
        {
            using original_shape = dimension_t<_TensorLike>;

        public:
            using value_type = value_type_t<_TensorLike>;
            using shape = shape_idx::transpose_t<original_shape, is_Matrix_T>;

            constexpr explicit transpose(_TensorLike &t) : _value{t}
            {
            }

            /// @brief Get a coordinate
            /// @tparam K coordinate to get
            /// @return the coordinate
            CPIE_VIEW_TENSOR_K_GET_DECLARE
            {
                using sel = shape_idx::map_linear_2_select_t<shape, K>;
                using orignal_sel = shape_idx::transpose_t<sel, is_Matrix_T>;
                return cpie::mpl::_get<shape_idx::map_select_2_linear_v<original_shape, orignal_sel>>(_value);
            }

            /// @brief Get a coordinate
            /// @tparam K coordinate to get
            /// @return the coordinate
            CPIE_VIEW_TENSOR_KS_GET_DECLARE
            {
                using sel = shape_idx::select<K...>;
                using orignal_sel = shape_idx::transpose_t<sel, is_Matrix_T>;
                return cpie::mpl::_get<shape_idx::map_select_2_linear_v<original_shape, orignal_sel>>(_value);
            }

            /// @brief Set a coordinate
            /// @tparam K coordinate to set
            CPIE_VIEW_TENSOR_K_SET_DECLARE
            {
                using sel = shape_idx::map_linear_2_select_t<shape, K>;
                using orignal_sel = shape_idx::transpose_t<sel, is_Matrix_T>;
                cpie::mpl::_set<shape_idx::map_select_2_linear_v<original_shape, orignal_sel>>(_value, v);
            }

            /// @brief Set a coordinate
            /// @tparam K coordinate to set
            CPIE_VIEW_TENSOR_KS_SET_DECLARE
            {
                using sel = shape_idx::select<K...>;
                using orignal_sel = shape_idx::transpose_t<sel, is_Matrix_T>;
                cpie::mpl::_set<shape_idx::map_select_2_linear_v<original_shape, orignal_sel>>(_value, v);
            }

        private:
            _TensorLike &_value;
        };

        template <concepts::PieTensorLike _TensorLike, bool is_Matrix_T>
        class const_transpose
        {
            using ref_type = transpose<const _TensorLike, is_Matrix_T>;

        public:
            using value_type = ref_type::value_type;
            using shape = ref_type::shape;

            constexpr explicit const_transpose(const _TensorLike &t) : _ref{t}
            {
            }

            CPIE_VIEW_CONST_CLS_GET_DEFINE(_ref)

        private:
            transpose<const _TensorLike, is_Matrix_T> _ref;
        };

    } // namespace views

    template <concepts::PieTensorLike _TensorLike>
    constexpr auto v_T(const _TensorLike &t)
    {
        return views::transpose<_TensorLike, false>(t);
    }

    template <concepts::PieTensorLike _TensorLike>
    constexpr auto v_MT(const _TensorLike &t)
    {
        return views::transpose<_TensorLike, true>(t);
    }

    template <concepts::PieTensorLike _TensorLike>
    constexpr auto x_T(const _TensorLike &t)
    {
        return views::const_transpose<_TensorLike, false>(t);
    }

    template <concepts::PieTensorLike _TensorLike>
    constexpr auto x_MT(const _TensorLike &t)
    {
        return views::const_transpose<_TensorLike, true>(t);
    }

    namespace traits
    {
        // using namespace views;

        template <typename _TensorLike, bool is_Matrix_T>
        struct is_bijective<transpose<_TensorLike, is_Matrix_T>> : std::true_type
        {
        };

        template <typename _TensorLike, bool is_Matrix_T>
        struct is_bijective<const_transpose<_TensorLike, is_Matrix_T>> : std::true_type
        {
        };

        template <typename _TensorLike, bool is_Matrix_T>
        struct is_contiguous<transpose<_TensorLike, is_Matrix_T>> : std::false_type
        {
        };

        template <typename _TensorLike, bool is_Matrix_T>
        struct is_contiguous<const_transpose<_TensorLike, is_Matrix_T>> : std::false_type
        {
        };

        CPIE_VIEW_TRAITS_DEFINE_KS(
            CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS2(transpose, CPIE_MACRO_TEMPLATE_ARGS1(_TensorLike), CPIE_MACRO_TEMPLATE_ARGS1(is_Matrix_T)),
            CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CONST_CLS2(transpose, CPIE_MACRO_TEMPLATE_ARGS1(_TensorLike), CPIE_MACRO_TEMPLATE_ARGS1(is_Matrix_T)),
            CPIE_MACRO_ARG(CPIE_MACRO_TEMPLATE_ARGS_DEC1(_TensorLike), CPIE_MACRO_TEMPLATE_NONTYPE_ARGS_DEC1(bool, is_Matrix_T)),
            transpose)
    } // namespace traits
}