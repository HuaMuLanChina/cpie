#include "mpl/tensor/views/VIEW_DEFINATION.HXX"

namespace cpie::mpl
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

            constexpr explicit transpose(refer_type t) : _ref{t}
            {
                // if constexpr (concepts::PieView<T>)
                // {
                //     std::cout << "view construct" << std::endl;
                // }
                // else
                // {
                //     std::cout << "non-view construct" << std::endl;
                // }
            }

            /// @brief Get a coordinate
            /// @tparam K coordinate to get
            /// @return the coordinate
            CPIE_VIEW_TENSOR_K_GET_DECLARE
            {
                using sel = shape_idx::map_linear_2_select_t<shape, K>;
                using orignal_sel = shape_idx::reorder_t<sel, move_axis_reverse>;
                return cpie::mpl::get<shape_idx::map_select_2_linear_v<original_shape, orignal_sel>>(_ref);
            }

            /// @brief Get a coordinate
            /// @tparam K coordinate to get
            /// @return the coordinate
            CPIE_VIEW_TENSOR_KS_GET_DECLARE
            {
                using sel = shape_idx::axis_select<K...>;
                using orignal_sel = shape_idx::reorder_t<sel, move_axis_reverse>;
                return cpie::mpl::get<shape_idx::map_select_2_linear_v<original_shape, orignal_sel>>(_ref);
            }

            /// @brief Set a coordinate
            /// @tparam K coordinate to set
            CPIE_VIEW_TENSOR_K_SET_DECLARE
            {
                using sel = shape_idx::map_linear_2_select_t<shape, K>;
                using orignal_sel = shape_idx::reorder_t<sel, move_axis_reverse>;
                cpie::mpl::set<shape_idx::map_select_2_linear_v<original_shape, orignal_sel>>(_ref, v);
            }

            /// @brief Set a coordinate
            /// @tparam K coordinate to set
            CPIE_VIEW_TENSOR_KS_SET_DECLARE
            {
                using sel = shape_idx::axis_select<K...>;
                using orignal_sel = shape_idx::reorder_t<sel, move_axis_reverse>;
                cpie::mpl::set<shape_idx::map_select_2_linear_v<original_shape, orignal_sel>>(_ref, v);
            }

        private:
            refer_type _ref;
        };

        template <concepts::PieTensorLike T, typename _From, typename _To>
        class const_transpose
        {
            using ref_type = transpose<const T, _From, _To>;

        public:
            using value_type = ref_type::value_type;
            using shape = ref_type::shape;

            constexpr explicit const_transpose(const T &t) : _ref{t}
            {
                // std::cout << type_name<std::remove_const_t<std::remove_reference_t<T>>> << std::endl;
                // std::cout << "copy construct" << sizeof(T) << std::endl;
            }

            // constexpr explicit const_transpose(T &&t) : _ref{t}
            // {
            //     std::cout << type_name<std::remove_const_t<std::remove_reference_t<T>>> << std::endl;
            //     std::cout << "move construct" << sizeof(T) << std::endl;
            // }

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
    _NODISCARD constexpr auto v_moveaxis(T &&v)
    {
        using NoRefer = std::remove_reference_t<T>;
        using FROM = shape_idx::normalize_axis_selection_t<_From, NoRefer::size()>;
        using TO = shape_idx::normalize_axis_selection_t<_To, NoRefer::size()>;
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
    _NODISCARD constexpr auto x_moveaxis(T &&v)
    {
        using NoRefer = std::remove_reference_t<T>;
        using FROM = shape_idx::normalize_axis_selection_t<_From, NoRefer::size()>;
        using TO = shape_idx::normalize_axis_selection_t<_To, NoRefer::size()>;
        return views::const_transpose<NoRefer, FROM, TO>(std::forward<T>(v));
    }

    //------------------------------swap_axis------------------------------

    template <t_normalized_axis A0, t_normalized_axis A1, typename T>
    _NODISCARD constexpr auto v_swap_axis(T &&v)
    {
        using NoRefer = std::remove_reference_t<T>;
        using FROM = shape_idx::u_range_to_t<dimension_t<T>::size()>;
        using TO = shape_idx::swap_t<FROM, A0, A1>;
        return views::transpose<NoRefer, FROM, TO>(std::forward<T>(v));
    };

    template <t_normalized_axis A0, t_normalized_axis A1, typename T>
    _NODISCARD constexpr auto x_swap_axis(T &&v)
    {
        using NoRefer = std::remove_reference_t<T>;
        using FROM = shape_idx::u_range_to_t<dimension_t<T>::size()>;
        using TO = shape_idx::swap_t<FROM, A0, A1>;
        return views::const_transpose<NoRefer, FROM, TO>(std::forward<T>(v));
    };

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

        CPIE_MPL_PIPES_DEF_XV_O1_WITH_TARGS(moveaxis,
                                            CPIE_MACRO_ARG(concepts::PieAxisSelect _From, concepts::PieAxisSelect _To), CPIE_MACRO_ARG(_From, _To),
                                            CPIE_MACRO_ARG(concepts::PieAxisAselect _From, concepts::PieAxisAselect _To), CPIE_MACRO_ARG(_From, _To))

        CPIE_MPL_PIPES_DEF_XV_WITH_TARGS(swap_axis,
                                         CPIE_MACRO_ARG(t_normalized_axis A0, t_normalized_axis A1),
                                         CPIE_MACRO_ARG(A0, A1))

    } // namespace operators::pipes

}