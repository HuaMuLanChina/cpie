#include "VIEW_DEFINATION.HXX"

namespace cpie::mpl
{
    namespace views
    {
        template <typename T, typename Reps>
        class tile_view
        {
            using src_shape = dimension_t<T>;

        public:
            using value_type = value_type_t<T>;
            using shape = shape_idx::tile_shape_t<src_shape, Reps>;

            constexpr explicit tile_view(T &v) : _value{v}
            {
            }

            /// @brief Get use a flattened linear address K
            /// @tparam K  to get
            /// @return the data at K
            CPIE_VIEW_TENSOR_K_GET_DECLARE
            {
                using sel = shape_idx::map_linear_2_select_t<shape, K>;
                using src_sel = shape_idx::tile_mapping_t<src_shape, sel>;
                return cpie::mpl::get<shape_idx::map_select_2_linear_v<src_shape, src_sel>>(_value);
            }

            /// @brief Use indices K to select data
            /// @tparam K indices
            /// @return the data at K
            CPIE_VIEW_TENSOR_KS_GET_DECLARE
            {
                using sel = shape_idx::select<K...>;
                using src_sel = shape_idx::tile_mapping_t<src_shape, sel>;
                return cpie::mpl::get<src_sel>(_value);
            }

            /// @brief Set use a flattened linear address K
            /// @tparam K  to get
            CPIE_VIEW_TENSOR_K_SET_DECLARE
            {
                using sel = shape_idx::map_linear_2_select_t<shape, K>;
                using src_sel = shape_idx::tile_mapping_t<src_shape, sel>;
                cpie::mpl::set<shape_idx::map_select_2_linear_v<src_shape, src_sel>>(_value, v);
            }

            /// @brief Use indices K to select data
            /// @tparam K indices
            CPIE_VIEW_TENSOR_KS_SET_DECLARE
            {
                using sel = shape_idx::select<K...>;
                using src_sel = shape_idx::tile_mapping_t<src_shape, sel>;
                cpie::mpl::set<src_sel>(_value, v);
            }

        private:
            T &_value;
        };

        template <typename T, typename Reps>
        class const_tile_view
        {
            using ref_type = tile_view<const T, Reps>;

        public:
            using value_type = ref_type::value_type;
            using shape = ref_type::shape;
            constexpr explicit const_tile_view(const T &v) : _ref(v)
            {
            }

            CPIE_VIEW_CONST_CLS_GET_DEFINE(_ref)

        private:
            ref_type _ref;
        };

    } // namespace views

    template <typename R, concepts::PieTensorLike T>
    _NODISCARD constexpr auto v_tile(T &v)
    {
        return views::tile_view<T, R>(v);
    }

    template <size_t... R, concepts::PieTensorLike T>
    _NODISCARD constexpr auto v_tile(T &v)
    {
        using Reps = idx_seq::idx_sequence<size_t, R...>;
        return v_tile<Reps>(v);
    }

    template <typename Reps, concepts::PieTensorLike T>
    _NODISCARD constexpr auto x_tile(const T &v)
    {
        return views::const_tile_view<T, Reps>(v);
    }

    template <size_t... R, concepts::PieTensorLike T>
    _NODISCARD constexpr auto x_tile(const T &v)
    {
        using Reps = idx_seq::idx_sequence<size_t, R...>;
        return x_tile<Reps>(v);
    }

    namespace traits
    {
        template <typename T, typename Reps>
        struct is_bijective<tile_view<T, Reps>> : std::false_type
        {
        };

        template <typename T, typename Reps>
        struct is_bijective<const_tile_view<T, Reps>> : std::false_type
        {
        };

        template <typename T, typename Reps>
        struct is_contiguous<tile_view<T, Reps>> : std::false_type
        {
        };

        template <typename T, typename Reps>
        struct is_contiguous<const_tile_view<T, Reps>> : std::false_type
        {
        };

        CPIE_VIEW_TRAITS_DEFINE_KS_T2(tile_view, T, Reps, tile)
    } // namespace traits

    namespace operators::pipes
    {
        CPIE_MPL_PIPES_DEF_XV_O1_WITH_TARGS(tile,
                                              CPIE_MACRO_ARG(typename Reps), CPIE_MACRO_ARG(Reps),
                                              CPIE_MACRO_ARG(size_t... R), CPIE_MACRO_ARG(R...))
    }
}