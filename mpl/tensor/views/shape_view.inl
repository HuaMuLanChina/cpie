#include "VIEW_DEFINATION.HXX"

namespace cpie::mpl
{
    namespace views
    {
        template <concepts::PieTensorLike _TensorLike, concepts::PieShape _Tshape>
            requires(shape_idx::prod_v<dimension_t<_TensorLike>> == shape_idx::prod_v<_Tshape>)
        class shape_view
        {
        public:
            using value_type = value_type_t<_TensorLike>;
            using shape = _Tshape;
            constexpr explicit shape_view(_TensorLike &v) : _value{v}
            {
            }

            /// @brief Get use a flattened linear address K
            /// @tparam K  to get
            /// @return the data at K
            CPIE_VIEW_TENSOR_K_GET_DECLARE
            {
                return cpie::mpl::get<K>(_value);
            }

            /// @brief Use indices K to select data
            /// @tparam K indices
            /// @return the data at K
            CPIE_VIEW_TENSOR_KS_GET_DECLARE
            {
                return cpie::mpl::get<shape_idx::map_indices_2_linear_v<shape, K...>>(_value);
            }

            /// @brief Set use a flattened linear address K
            /// @tparam K  to get
            CPIE_VIEW_TENSOR_K_SET_DECLARE
            {
                cpie::mpl::set<K>(_value, v);
            }

            /// @brief Use indices K to select data
            /// @tparam K indices
            CPIE_VIEW_TENSOR_KS_SET_DECLARE
            {
                cpie::mpl::set<shape_idx::map_indices_2_linear_v<shape, K...>>(_value, v);
            }

        private:
            _TensorLike &_value;
        };

        template <concepts::PieTensorLike _TensorLike, concepts::PieShape _Tshape>
            requires(shape_idx::prod_v<dimension_t<_TensorLike>> == shape_idx::prod_v<_Tshape>)
        class const_shape_view
        {
            using ref_type = shape_view<const _TensorLike, _Tshape>;

        public:
            using value_type = ref_type::value_type;
            using shape = ref_type::shape;
            constexpr explicit const_shape_view(const _TensorLike &v) : _ref{v}
            {
            }

            CPIE_VIEW_CONST_CLS_GET_DEFINE(_ref)

        private:
            shape_view<const _TensorLike, _Tshape> _ref;
        };

    } // namespace views

    namespace traits
    {
        // using namespace views;
        template <typename _TensorLike, typename _Tshape>
        struct is_bijective<shape_view<_TensorLike, _Tshape>> : is_bijective<_TensorLike>
        {
        };

        template <typename _TensorLike, typename _Tshape>
        struct is_bijective<const_shape_view<_TensorLike, _Tshape>> : is_bijective<_TensorLike>
        {
        };

        template <typename _TensorLike, typename _Tshape>
        struct is_contiguous<shape_view<_TensorLike, _Tshape>> : is_contiguous<_TensorLike>
        {
        };

        template <typename _TensorLike, typename _Tshape>
        struct is_contiguous<const_shape_view<_TensorLike, _Tshape>> : is_contiguous<_TensorLike>
        {
        };

        CPIE_VIEW_TRAITS_DEFINE_KS_T2(shape_view, _TensorLike, _Tshape, reshape)

    } // namespace traits

    //---------------------------------reshape---------------------------------
    template <concepts::PieShape _Tshape, concepts::PieTensorLike _TensorLike>
    constexpr auto v_reshape(_TensorLike &v)
    {
        return views::shape_view<_TensorLike, _Tshape>(v);
    }

    template <concepts::PieAshape _Tashape, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto v_Reshape(_TensorLike &v)
    {
        using refshape = dimension_t<_TensorLike>;
        return v_reshape<shape_idx::normalize_shape_t<refshape, _Tashape>>(v);
    };

    template <t_dimension... Indices, concepts::PieTensorLike _TensorLike>
    constexpr auto v_reshape(_TensorLike &v)
    {
        return v_reshape<shape_idx::shape<Indices...>>(v);
    }

    template <t_aselect... Indices, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto v_Reshape(_TensorLike &v)
    {
        using ashape = shape_idx::ashape<Indices...>;
        using refshape = dimension_t<_TensorLike>;
        using shape = shape_idx::normalize_shape_t<refshape, ashape>;
        return v_reshape<shape>(v);
    };

    template <concepts::PieShape _Tshape, concepts::PieTensorLike _TensorLike>
    constexpr auto x_reshape(const _TensorLike &v)
    {
        return views::const_shape_view<_TensorLike, _Tshape>(v);
    }

    template <concepts::PieAshape _Tashape, concepts::PieTensorLike _TensorLike>
    constexpr auto x_Reshape(const _TensorLike &v)
    {
        using refshape = dimension_t<_TensorLike>;
        return x_reshape<shape_idx::normalize_shape_t<refshape, _Tashape>>(v);
    }

    template <t_dimension... Indices, concepts::PieTensorLike _TensorLike>
    constexpr auto x_reshape(const _TensorLike &v)
    {
        return x_reshape<shape_idx::shape<Indices...>>(v);
    }

    template <t_aselect... Indices, concepts::PieTensorLike _TensorLike>
    constexpr auto x_Reshape(const _TensorLike &v)
    {
        using ashape = shape_idx::ashape<Indices...>;
        using refshape = dimension_t<_TensorLike>;
        using shape = shape_idx::normalize_shape_t<refshape, ashape>;
        return x_reshape<shape>(v);
    }
    //---------------------------------expand_dims---------------------------------

    template <concepts::PieAxisSelect _Tselect, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto v_expand_dims(_TensorLike &v)
    {
        using sorted = shape_idx::insert_sort_t<_Tselect>;
        using ref_shape = dimension_t<_TensorLike>;
        using sorted_shape = shape_idx::expand_dims_t<ref_shape, sorted>;
        return v_reshape<sorted_shape>(v);
    };

    template <concepts::PieAxisAselect _Tselect, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto v_Expand_dims(_TensorLike &v)
    {
        using select = shape_idx::normalize_axis_selection_t<_Tselect, dimension_t<_TensorLike>::size() + _Tselect::size()>;
        return v_expand_dims<select>(v);
    };

    template <t_dimension... Indices, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto v_expand_dims(_TensorLike &v)
    {
        using select = shape_idx::select<Indices...>;
        return v_expand_dims<select>(v);
    };

    template <t_aselect... Indices, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto v_Expand_dims(_TensorLike &v)
    {
        using aselect = shape_idx::aselect<Indices...>;
        return v_Expand_dims<aselect>(v);
    };

    template <concepts::PieAxisSelect _Tselect, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto x_expand_dims(_TensorLike &v)
    {
        using sorted = shape_idx::insert_sort_t<_Tselect>;
        using ref_shape = dimension_t<_TensorLike>;
        using sorted_shape = shape_idx::expand_dims_t<ref_shape, sorted>;
        return x_reshape<sorted_shape>(v);
    };

    template <concepts::PieAxisAselect _Tselect, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto x_Expand_dims(_TensorLike &v)
    {
        using select = shape_idx::normalize_axis_selection_t<_Tselect, dimension_t<_TensorLike>::size() + _Tselect::size()>;
        return x_expand_dims<select>(v);
    };

    template <t_dimension... Indices, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto x_expand_dims(_TensorLike &v)
    {
        using select = shape_idx::select<Indices...>;
        return x_expand_dims<select>(v);
    };

    template <t_aselect... Indices, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto x_Expand_dims(_TensorLike &v)
    {
        using aselect = shape_idx::aselect<Indices...>;
        return x_Expand_dims<aselect>(v);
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
