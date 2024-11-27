#include "VIEW_DEFINATION.HXX"

namespace cpie::mpl
{
    namespace views
    {
        template <concepts::PieTensorLike T, concepts::PieShape _Tshape>
            requires(shape_idx::prod_v<dimension_t<T>> == shape_idx::prod_v<_Tshape>)
        class shape_view
        {
        public:
            using refer_type = std::conditional_t<concepts::PieView<T>, T, std::add_lvalue_reference_t<T>>;
            using value_type = value_type_t<T>;
            using shape = _Tshape;
            constexpr explicit shape_view(refer_type v) : _ref{v}
            {
            }

            /// @brief Get use a flattened linear address K
            /// @tparam K  to get
            /// @return the data at K
            CPIE_VIEW_TENSOR_K_GET_DECLARE
            {
                return cpie::mpl::get<K>(_ref);
            }

            /// @brief Use indices K to select data
            /// @tparam K indices
            /// @return the data at K
            CPIE_VIEW_TENSOR_KS_GET_DECLARE
            {
                return cpie::mpl::get<shape_idx::map_indices_2_linear_v<shape, K...>>(_ref);
            }

            /// @brief Set use a flattened linear address K
            /// @tparam K  to get
            CPIE_VIEW_TENSOR_K_SET_DECLARE
            {
                cpie::mpl::set<K>(_ref, v);
            }

            /// @brief Use indices K to select data
            /// @tparam K indices
            CPIE_VIEW_TENSOR_KS_SET_DECLARE
            {
                cpie::mpl::set<shape_idx::map_indices_2_linear_v<shape, K...>>(_ref, v);
            }

        private:
            refer_type _ref;
        };

        template <concepts::PieTensorLike T, concepts::PieShape _Tshape>
            requires(shape_idx::prod_v<dimension_t<T>> == shape_idx::prod_v<_Tshape>)
        class const_shape_view
        {
            using ref_type = shape_view<const T, _Tshape>;

        public:
            using value_type = ref_type::value_type;
            using shape = ref_type::shape;
            constexpr explicit const_shape_view(const T &v) : _ref{v}
            {
            }

            CPIE_VIEW_CONST_CLS_GET_DEFINE(_ref)

        private:
            shape_view<const T, _Tshape> _ref;
        };

    } // namespace views

    namespace traits
    {
        // using namespace views;
        template <typename T, typename _Tshape>
        struct is_bijective<shape_view<T, _Tshape>> : is_bijective<T>
        {
        };

        template <typename T, typename _Tshape>
        struct is_bijective<const_shape_view<T, _Tshape>> : is_bijective<T>
        {
        };

        template <typename T, typename _Tshape>
        struct is_contiguous<shape_view<T, _Tshape>> : is_contiguous<T>
        {
        };

        template <typename T, typename _Tshape>
        struct is_contiguous<const_shape_view<T, _Tshape>> : is_contiguous<T>
        {
        };

        CPIE_VIEW_TRAITS_DEFINE_KS_T2(shape_view, T, _Tshape, reshape)

    } // namespace traits

    //---------------------------------reshape---------------------------------
    template <concepts::PieShape _Tshape, typename T>
    constexpr auto v_reshape(T &&v)
    {
        using NoRefer = std::remove_reference_t<T>;
        return views::shape_view<NoRefer, _Tshape>(std::forward<T>(v));
    }

    template <concepts::PieAshape _Tashape, typename T>
    _NODISCARD constexpr auto v_Reshape(T &&v)
    {
        using refshape = dimension_t<T>;
        return v_reshape<shape_idx::normalize_shape_t<refshape, _Tashape>>(std::forward<T>(v));
    };

    template <t_dimension... Indices, typename T>
    constexpr auto v_reshape(T &&v)
    {
        return v_reshape<shape_idx::shape<Indices...>>(std::forward<T>(v));
    }

    template <t_aselect... Indices, typename T>
    _NODISCARD constexpr auto v_Reshape(T &&v)
    {
        using ashape = shape_idx::ashape<Indices...>;
        using refshape = dimension_t<T>;
        using shape = shape_idx::normalize_shape_t<refshape, ashape>;
        return v_reshape<shape>(std::forward<T>(v));
    };

    template <concepts::PieShape _Tshape, typename T>
    constexpr auto x_reshape(T &&v)
    {
        using NoRefer = std::remove_reference_t<T>;
        return views::const_shape_view<NoRefer, _Tshape>(std::forward<T>(v));
    }

    template <concepts::PieAshape _Tashape, typename T>
    constexpr auto x_Reshape(T &&v)
    {
        using refshape = dimension_t<T>;
        return x_reshape<shape_idx::normalize_shape_t<refshape, _Tashape>>(std::forward<T>(v));
    }

    template <t_dimension... Indices, typename T>
    constexpr auto x_reshape(T &&v)
    {
        return x_reshape<shape_idx::shape<Indices...>>(std::forward<T>(v));
    }

    template <t_aselect... Indices, typename T>
    constexpr auto x_Reshape(T &&v)
    {
        using ashape = shape_idx::ashape<Indices...>;
        using refshape = dimension_t<T>;
        using shape = shape_idx::normalize_shape_t<refshape, ashape>;
        return x_reshape<shape>(std::forward<T>(v));
    }
    //---------------------------------expand_dims---------------------------------

    template <concepts::PieAxisSelect _Tselect, typename T>
    _NODISCARD constexpr auto v_expand_dims(T &&v)
    {
        using sorted = shape_idx::insert_sort_t<_Tselect>;
        using ref_shape = dimension_t<T>;
        using sorted_shape = shape_idx::expand_dims_t<ref_shape, sorted>;
        return v_reshape<sorted_shape>(std::forward<T>(v));
    };

    template <concepts::PieAxisAselect _Tselect, typename T>
    _NODISCARD constexpr auto v_Expand_dims(T &&v)
    {
        using select = shape_idx::normalize_axis_selection_t<_Tselect, dimension_t<T>::size() + _Tselect::size()>;
        return v_expand_dims<select>(std::forward<T>(v));
    };

    template <t_dimension... Indices, typename T>
    _NODISCARD constexpr auto v_expand_dims(T &&v)
    {
        using select = shape_idx::select<Indices...>;
        return v_expand_dims<select>(std::forward<T>(v));
    };

    template <t_aselect... Indices, typename T>
    _NODISCARD constexpr auto v_Expand_dims(T &&v)
    {
        using aselect = shape_idx::aselect<Indices...>;
        return v_Expand_dims<aselect>(std::forward<T>(v));
    };

    template <concepts::PieAxisSelect _Tselect, typename T>
    _NODISCARD constexpr auto x_expand_dims(T &&v)
    {
        using sorted = shape_idx::insert_sort_t<_Tselect>;
        using ref_shape = dimension_t<T>;
        using sorted_shape = shape_idx::expand_dims_t<ref_shape, sorted>;
        return x_reshape<sorted_shape>(std::forward<T>(v));
    };

    template <concepts::PieAxisAselect _Tselect, typename T>
    _NODISCARD constexpr auto x_Expand_dims(T &&v)
    {
        using select = shape_idx::normalize_axis_selection_t<_Tselect, dimension_t<T>::size() + _Tselect::size()>;
        return x_expand_dims<select>(std::forward<T>(v));
    };

    template <t_dimension... Indices, typename T>
    _NODISCARD constexpr auto x_expand_dims(T &&v)
    {
        using select = shape_idx::select<Indices...>;
        return x_expand_dims<select>(std::forward<T>(v));
    };

    template <t_aselect... Indices, typename T>
    _NODISCARD constexpr auto x_Expand_dims(T &&v)
    {
        using aselect = shape_idx::aselect<Indices...>;
        return x_Expand_dims<aselect>(std::forward<T>(v));
    };

    namespace operators::pipes
    {
        CPIE_MPL_PIPES_DEF_XV_O1_WITH_TARGS(reshape,
                                            CPIE_MACRO_ARG(concepts::PieShape _Tshape), CPIE_MACRO_ARG(_Tshape),
                                            CPIE_MACRO_ARG(t_dimension... Indices), CPIE_MACRO_ARG(Indices...))

        CPIE_MPL_PIPES_DEF_XV_O1_WITH_TARGS(Reshape,
                                            CPIE_MACRO_ARG(concepts::PieAshape _Tshape), CPIE_MACRO_ARG(_Tshape),
                                            CPIE_MACRO_ARG(t_aselect... Indices), CPIE_MACRO_ARG(Indices...))

        CPIE_MPL_PIPES_DEF_XV_O1_WITH_TARGS(expand_dims,
                                            CPIE_MACRO_ARG(concepts::PieAxisSelect _Tselect), CPIE_MACRO_ARG(_Tselect),
                                            CPIE_MACRO_ARG(t_dimension... Indices), CPIE_MACRO_ARG(Indices...))

        CPIE_MPL_PIPES_DEF_XV_O1_WITH_TARGS(Expand_dims,
                                            CPIE_MACRO_ARG(concepts::PieAxisAselect _Tselect), CPIE_MACRO_ARG(_Tselect),
                                            CPIE_MACRO_ARG(t_aselect... Indices), CPIE_MACRO_ARG(Indices...))

    } // namespace operators::pipes
}
