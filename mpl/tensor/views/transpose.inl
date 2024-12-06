#include "mpl/tensor/views/VIEW_DEFINATION.HXX"

namespace cpie
{
    namespace views
    {
        template <concepts::PieTensorLike T, typename _From, typename _To>
        class transpose
        {
            using original_shape = dimension_t<T>;
            using move_axis = shape_idx::moveaxis_t<_From, _To, original_shape::size()>;
            using move_axis_reverse = shape_idx::moveaxis_t<_To, _From, original_shape::size()>;

        public:
            using refer_type = std::conditional_t<concepts::PieView<T>, T, std::add_lvalue_reference_t<T>>;
            using value_type = value_type_t<T>;
            using shape = shape_idx::reorder_t<original_shape, move_axis>;

            CPIE_VIEW_CLS_CONSTRUCTOR_DEFINE_T1(transpose, T, _ref)

            /// @brief Get a coordinate
            /// @tparam K coordinate to get
            /// @return the coordinate
            CPIE_VIEW_TENSOR_K_GET_DECLARE
            {
                using sel = shape_idx::map_linear_2_select_t<shape, K>;
                using orignal_sel = shape_idx::reorder_t<sel, move_axis_reverse>;
                return cpie::get<shape_idx::map_select_2_linear_v<original_shape, orignal_sel>>(_ref);
            }

            /// @brief Get a coordinate
            /// @tparam K coordinate to get
            /// @return the coordinate
            CPIE_VIEW_TENSOR_KS_GET_DECLARE
            {
                using sel = shape_idx::axis_select<K...>;
                using orignal_sel = shape_idx::reorder_t<sel, move_axis_reverse>;
                return cpie::get<shape_idx::map_select_2_linear_v<original_shape, orignal_sel>>(_ref);
            }

            /// @brief Set a coordinate
            /// @tparam K coordinate to set
            CPIE_VIEW_TENSOR_K_SET_DECLARE
            {
                using sel = shape_idx::map_linear_2_select_t<shape, K>;
                using orignal_sel = shape_idx::reorder_t<sel, move_axis_reverse>;
                cpie::set<shape_idx::map_select_2_linear_v<original_shape, orignal_sel>>(_ref, v);
            }

            /// @brief Set a coordinate
            /// @tparam K coordinate to set
            CPIE_VIEW_TENSOR_KS_SET_DECLARE
            {
                using sel = shape_idx::axis_select<K...>;
                using orignal_sel = shape_idx::reorder_t<sel, move_axis_reverse>;
                cpie::set<shape_idx::map_select_2_linear_v<original_shape, orignal_sel>>(_ref, v);
            }

        private:
            refer_type _ref;
        };

        template <concepts::PieTensorLike T, typename _From, typename _To>
        class const_transpose
        {

        public:
            using ref_type = transpose<const T, _From, _To>;
            using value_type = ref_type::value_type;
            using shape = ref_type::shape;

            CPIE_VIEW_CONST_CLS_CONSTRUCTOR_DEFINE_T1(transpose, T, _ref)

            CPIE_VIEW_CONST_CLS_GET_DEFINE(_ref)

        private:
            ref_type _ref;
        };
    } // namespace views

    template <typename T>
    constexpr auto v_T(T &&v)
    {
        using NoRefer = std::remove_reference_t<T>;
        using shape = dimension_t<T>;
        using FROM = shape_idx::u_range_to_t<shape::size()>;
        using TO = shape_idx::axis_transpose_t<shape::size(), false>;
        return views::transpose<NoRefer, FROM, TO>(std::forward<T>(v));
    }

    template <typename T>
    constexpr auto v_MT(T &&v)
    {
        using NoRefer = std::remove_reference_t<T>;
        using shape = dimension_t<NoRefer>;
        using FROM = shape_idx::u_range_to_t<shape::size()>;
        using TO = shape_idx::axis_transpose_t<shape::size(), true>;
        return views::transpose<NoRefer, FROM, TO>(std::forward<T>(v));
    }

    template <typename T>
    constexpr auto x_T(T &&v)
    {
        using NoRefer = std::remove_reference_t<T>;
        using shape = dimension_t<T>;
        using FROM = shape_idx::u_range_to_t<shape::size()>;
        using TO = shape_idx::axis_transpose_t<shape::size(), false>;
        return views::const_transpose<NoRefer, FROM, TO>(std::forward<T>(v));
    }

    template <typename T>
    constexpr auto x_MT(T &&v)
    {
        using NoRefer = std::remove_reference_t<T>;
        using shape = dimension_t<NoRefer>;
        using FROM = shape_idx::u_range_to_t<shape::size()>;
        using TO = shape_idx::axis_transpose_t<shape::size(), true>;

        return views::const_transpose<NoRefer, FROM, TO>(std::forward<T>(v));
    }

    //------------------------------moveaxis------------------------------
    template <concepts::PieAxisSelect _From, concepts::PieAxisSelect _To, typename T>
    _NODISCARD constexpr auto v_moveaxis(T &&v)
    {
        static_assert(concepts::PieNonConstTensorLike<T>, "no set for const tensor-like, use x_somefunc instead.");
        using NoRefer = std::remove_reference_t<T>;
        return views::transpose<NoRefer, _From, _To>(std::forward<T>(v));
    }

    template <concepts::PieAxisAselect _From, concepts::PieAxisAselect _To, typename T>
    _NODISCARD constexpr auto v_Moveaxis(T &&v)
    {
        using shape = dimension_t<T>;
        using NoRefer = std::remove_reference_t<T>;
        using FROM = shape_idx::normalize_axis_selection_t<_From, shape::size()>;
        using TO = shape_idx::normalize_axis_selection_t<_To, shape::size()>;
        static_assert(concepts::PieNonConstTensorLike<T>, "no set for const tensor-like, use x_somefunc instead.");
        return views::transpose<NoRefer, FROM, TO>(std::forward<T>(v));
    }

    template <concepts::PieAxisSelect _From, concepts::PieAxisSelect _To, typename T>
    _NODISCARD constexpr auto x_moveaxis(T &&v)
    {
        using NoRefer = std::remove_reference_t<T>;
        return views::const_transpose<NoRefer, _From, _To>(std::forward<T>(v));
    }

    template <concepts::PieAxisAselect _From, concepts::PieAxisAselect _To, typename T>
    _NODISCARD constexpr auto x_Moveaxis(T &&v)
    {
        using shape = dimension_t<T>;
        using NoRefer = std::remove_reference_t<T>;
        using FROM = shape_idx::normalize_axis_selection_t<_From, shape::size()>;
        using TO = shape_idx::normalize_axis_selection_t<_To, shape::size()>;
        return views::const_transpose<NoRefer, FROM, TO>(std::forward<T>(v));
    }

    //------------------------------swap_axis------------------------------

    template <t_normalized_axis A0, t_normalized_axis A1, typename T>
    _NODISCARD constexpr auto v_swapaxes(T &&v)
    {
        using NoRefer = std::remove_reference_t<T>;
        using FROM = shape_idx::u_range_to_t<dimension_t<T>::size()>;
        using TO = shape_idx::swap_t<FROM, A0, A1>;
        return views::transpose<NoRefer, FROM, TO>(std::forward<T>(v));
    };

    template <t_axis A0, t_axis A1, typename T>
    _NODISCARD constexpr auto v_Swapaxes(T &&v)
    {
        using shape = dimension_t<T>;
        return v_swapaxes<shape_idx::axis_v<shape, A0>, shape_idx::axis_v<shape, A1>>(std::forward<T>(v));
    }

    template <t_normalized_axis A0, t_normalized_axis A1, typename T>
    _NODISCARD constexpr auto x_swapaxes(T &&v)
    {
        using NoRefer = std::remove_reference_t<T>;
        using FROM = shape_idx::u_range_to_t<dimension_t<T>::size()>;
        using TO = shape_idx::swap_t<FROM, A0, A1>;
        return views::const_transpose<NoRefer, FROM, TO>(std::forward<T>(v));
    };

    template <t_axis A0, t_axis A1, typename T>
    _NODISCARD constexpr auto x_Swapaxes(T &&v)
    {
        using shape = dimension_t<T>;
        return x_swapaxes<shape_idx::axis_v<shape, A0>, shape_idx::axis_v<shape, A1>>(std::forward<T>(v));
    }

    namespace traits
    {
        // using namespace views;

        template <typename T, typename _From, typename _To>
        struct is_bijective<transpose<T, _From, _To>> : std::true_type
        {
        };

        template <typename T, typename _From, typename _To>
        struct is_bijective<const_transpose<T, _From, _To>> : std::true_type
        {
        };

        template <typename T, typename _From, typename _To>
        struct is_contiguous<transpose<T, _From, _To>> : std::false_type
        {
        };

        template <typename T, typename _From, typename _To>
        struct is_contiguous<const_transpose<T, _From, _To>> : std::false_type
        {
        };

        CPIE_VIEW_TRAITS_DEFINE_KS_T3(transpose, T, _From, _To, transpose)
    } // namespace traits

    namespace operators::pipes
    {
        CPIE_MPL_PIPES_DEF_XV(T)

        CPIE_MPL_PIPES_DEF_XV(MT)

        CPIE_MPL_PIPES_DEF_XV_WITH_TARGS(moveaxis,
                                            CPIE_MACRO_ARG(concepts::PieAxisSelect _From, concepts::PieAxisSelect _To),
                                            CPIE_MACRO_ARG(_From, _To))

        CPIE_MPL_PIPES_DEF_XV_WITH_TARGS(Moveaxis,
                                            CPIE_MACRO_ARG(concepts::PieAxisAselect _From, concepts::PieAxisAselect _To),
                                            CPIE_MACRO_ARG(_From, _To))

        CPIE_MPL_PIPES_DEF_XV_WITH_TARGS(swapaxes,
                                         CPIE_MACRO_ARG(t_normalized_axis A0, t_normalized_axis A1),
                                         CPIE_MACRO_ARG(A0, A1))

        CPIE_MPL_PIPES_DEF_XV_WITH_TARGS(Swapaxes,
                                         CPIE_MACRO_ARG(t_axis A0, t_axis A1),
                                         CPIE_MACRO_ARG(A0, A1))

    } // namespace operators::pipes

}