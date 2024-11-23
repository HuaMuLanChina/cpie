#include "mpl/tensor/views/VIEW_DEFINATION.HXX"
#include "mpl/tensor/views/VIEW_PIPES.HXX"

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
            using value_type = value_type_t<T>;
            using shape = shape_idx::reorder_t<original_shape, move_axis>;

            constexpr explicit transpose(T &t) : _value{t}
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
            T &_value;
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
            }

            CPIE_VIEW_CONST_CLS_GET_DEFINE(_ref)

        private:
            ref_type _ref;
        };
    } // namespace views

    template <concepts::PieTensorLike T>
    constexpr auto v_T(T &t)
    {
        using shape = dimension_t<T>;
        using FROM = shape_idx::u_range_to_t<shape::size()>;
        using TO = shape_idx::axis_transpose_t<shape::size(), false>;
        return views::transpose<T, FROM, TO>(t);
    }

    template <concepts::PieTensorLike T>
    constexpr auto v_MT(T &t)
    {
        using shape = dimension_t<T>;
        using FROM = shape_idx::u_range_to_t<shape::size()>;
        using TO = shape_idx::axis_transpose_t<shape::size(), true>;
        return views::transpose<T, FROM, TO>(t);
    }

    template <concepts::PieTensorLike T>
    constexpr auto x_T(const T &t)
    {
        using shape = dimension_t<T>;
        using FROM = shape_idx::u_range_to_t<shape::size()>;
        using TO = shape_idx::axis_transpose_t<shape::size(), false>;
        return views::const_transpose<T, FROM, TO>(t);
    }

    template <concepts::PieTensorLike T>
    constexpr auto x_MT(const T &t)
    {
        using shape = dimension_t<T>;
        using FROM = shape_idx::u_range_to_t<shape::size()>;
        using TO = shape_idx::axis_transpose_t<shape::size(), true>;
        return views::const_transpose<T, FROM, TO>(t);
    }

    //------------------------------moveaxis------------------------------
    template <concepts::PieAxisSelect _From, concepts::PieAxisSelect _To, concepts::PieTensorLike T>
    _NODISCARD constexpr auto v_moveaxis(T &v)
    {
        return views::transpose<T, _From, _To>(v);
    }

    template <concepts::PieAxisAselect _From, concepts::PieAxisAselect _To, concepts::PieTensorLike T>
    _NODISCARD constexpr auto v_moveaxis(T &v)
    {
        using FROM = shape_idx::normalize_axis_selection_t<_From, T::size()>;
        using TO = shape_idx::normalize_axis_selection_t<_To, T::size()>;
        return views::transpose<T, FROM, TO>(v);
    }

    template <concepts::PieAxisSelect _From, concepts::PieAxisSelect _To, concepts::PieTensorLike T>
    _NODISCARD constexpr auto x_moveaxis(const T &v)
    {
        return views::const_transpose<T, _From, _To>(v);
    }

    template <concepts::PieAxisAselect _From, concepts::PieAxisAselect _To, concepts::PieTensorLike T>
    _NODISCARD constexpr auto x_moveaxis(const T &v)
    {
        using FROM = shape_idx::normalize_axis_selection_t<_From, T::size()>;
        using TO = shape_idx::normalize_axis_selection_t<_To, T::size()>;
        return views::const_transpose<T, FROM, TO>(v);
    }

    //------------------------------swap_axis------------------------------

    template <t_normalized_axis A0, t_normalized_axis A1, concepts::PieTensorLike T>
    _NODISCARD constexpr auto v_swap_axis(T &v)
    {
        using FROM = shape_idx::u_range_to_t<dimension_t<T>::size()>;
        using TO = shape_idx::swap_t<FROM, A0, A1>;
        return views::transpose<T, FROM, TO>(v);
    };

    template <t_normalized_axis A0, t_normalized_axis A1, concepts::PieTensorLike T>
    _NODISCARD constexpr auto x_swap_axis(const T &v)
    {
        using FROM = shape_idx::u_range_to_t<dimension_t<T>::size()>;
        using TO = shape_idx::swap_t<FROM, A0, A1>;
        return views::const_transpose<T, FROM, TO>(v);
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

    namespace pipes
    {
        CPIE_VIEWS_PIPES_DEF_XV(T)
        CPIE_VIEWS_PIPES_DEF_XV(MT)

        // CPIE_VIEWS_PIPES_DEF_XV_O1(moveaxis,
        //                            CPIE_MACRO_ARG(concepts::PieAxisSelect _From, concepts::PieAxisSelect _To, concepts::PieTensorLike T),
        //                            CPIE_MACRO_ARG(_From, _To, T),
        //                            CPIE_MACRO_ARG(concepts::PieAxisAselect _From, concepts::PieAxisAselect _To, concepts::PieTensorLike T),
        //                            CPIE_MACRO_ARG(_From, _To, T))

        // namespace details
        // {
        //     template <t_normalized_axis A0, t_normalized_axis A1>
        //     struct dummy_v_swap_axisT
        //     {
        //         template <concepts::PieTensorLike T>
        //         [[nodiscard]] constexpr auto operator()(T &v) { return cpie::mpl::v_swap_axis<A0, A1, T>(v); }
        //     };
        // }

        // template <t_normalized_axis A0, t_normalized_axis A1>
        // constexpr auto v_swap_axis() { return details::dummy_v_swap_axisT<A0, A1>{}; }

        // template <concepts::PieTensorLike T>
        // constexpr auto operator|(T &v, details::dummy_v_swap_axisT dummy) { return dummy.template operator()(v); }

        namespace details
        {
            template <t_normalized_axis A0, t_normalized_axis A1>
            struct dummy_x_swap_axisT
            {
                template <concepts::PieTensorLike T>
                [[nodiscard]] constexpr auto operator()(const T &v) const { return cpie::mpl::x_swap_axis<A0, A1, T>(v); }
            };
        }

        template <t_normalized_axis A0, t_normalized_axis A1>
        constexpr auto x_swap_axis() { return details::dummy_x_swap_axisT<A0, A1>{}; }

        template <t_normalized_axis A0, t_normalized_axis A1, concepts::PieTensorLike T>
        constexpr auto operator|(const T &v, details::dummy_x_swap_axisT<A0, A1> dummy) { return dummy.template operator()(v); }
        // CPIE_VIEWS_PIPES_DEF_XV(swap_axis,
        //                         CPIE_MACRO_ARG(t_normalized_axis A0, t_normalized_axis A1, concepts::PieTensorLike T),
        //                         CPIE_MACRO_ARG(A0, A1, T))

    } // namespace pipes

}