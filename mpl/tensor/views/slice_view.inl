#include "mpl/core/slice.hpp"
#include "mpl/utls/shape_format.hpp"
#include "VIEW_DEFINATION.HXX"

namespace cpie::mpl
{
    namespace views
    {
        /*
        TO DO   shape need review
        >>> b.shape
        (2, 3, 4)
        >>> b[1,2,:].shape
        (4,)
        >>> b[0:1,1:2,:].shape
        (1, 1, 4)
        >>> b[0:1,2,:].shape
        (1, 4)
        >>> b[0:1,1:2,:].shape
        */
        template <concepts::PieTensorLike T, typename... _TslicesList>
        class slice_view<T, type_list::typelist<_TslicesList...>>
        {
            using slices = type_list::typelist<_TslicesList...>;
            using _base_shape = dimension_t<T>;

        public:
            using refer_type = std::conditional_t<concepts::PieView<T>, T, std::add_lvalue_reference_t<T>>;
            using value_type = value_type_t<T>;
            using shape = shape_slc::slice_shape_t<_base_shape, slices>;
            constexpr explicit slice_view(refer_type v) : _ref{v}
            {
            }

            /// @brief Get a coordinate
            /// @tparam K coordinate to get
            /// @return the coordinate
            CPIE_VIEW_TENSOR_K_GET_DECLARE
            {
                // shape_idx::map_linear_2_select_t<shape, K> linear index K to select index shape(idx_sequence) within shape
                // map_slice_i_2_base_i_t transform to original select index shape(idx_sequence) within _base_shape;
                return cpie::mpl::get<shape_slc::map_slice_i_2_base_i_t<_base_shape, slices, shape_idx::map_linear_2_select_t<shape, K>>>(_ref);
            }

            /// @brief Get a coordinate
            /// @tparam K coordinate to get
            /// @return the coordinate
            CPIE_VIEW_TENSOR_KS_GET_DECLARE
            {
                return cpie::mpl::get<shape_slc::map_slice_i_2_base_i_t<_base_shape, slices, shape_idx::shape<K...>>>(_ref);
            }

            /// @brief Set a coordinate
            /// @tparam K coordinate to set
            CPIE_VIEW_TENSOR_K_SET_DECLARE
            {
                cpie::mpl::set<shape_slc::map_slice_i_2_base_i_t<_base_shape, slices, shape_idx::map_linear_2_select_t<shape, K>>>(_ref, v);
            }

            /// @brief Set a coordinate
            /// @tparam K coordinate to set
            CPIE_VIEW_TENSOR_KS_SET_DECLARE
            {
                cpie::mpl::set<shape_slc::map_slice_i_2_base_i_t<_base_shape, slices, shape_idx::shape<K...>>>(_ref, v);
            }

        private:
            refer_type _ref;
        };

        template <concepts::PieTensorLike T, typename... _TslicesList>
        class const_slice_view<T, type_list::typelist<_TslicesList...>>
        {
            using slices = type_list::typelist<_TslicesList...>;
            using ref_type = slice_view<const T, slices>;

        public:
            using value_type = ref_type::value_type;
            using shape = ref_type::shape;
            constexpr explicit const_slice_view(const T &v) : _ref(v)
            {
            }

            CPIE_VIEW_CONST_CLS_GET_DEFINE(_ref)

        private:
            slice_view<const T, slices> _ref;
        };

    } // namespace views

    template <concepts::_PieLrange _TslicesList, typename T>
    constexpr auto v_slice(T &&v)
    {
        using NoRefer = std::remove_reference_t<T>;
        return views::slice_view<NoRefer, _TslicesList>(std::forward<T>(v));
    }

    template <concepts::_PieLrange _TslicesList, typename T>
    constexpr auto x_slice(T &&v)
    {
        using NoRefer = std::remove_reference_t<T>;
        return views::const_slice_view<NoRefer, _TslicesList>(std::forward<T>(v));
    }

    template <concepts::PieLrange _TslicesList, typename T>
    constexpr auto v_Slice(T &&v)
    {
        using unsigned_slice = views::shape_slc::signed2real_t<dimension_t<T>, _TslicesList>;
        return v_slice<unsigned_slice>(std::forward<T>(v));
    }

    template <concepts::PieLrange _TslicesList, typename T>
    constexpr auto x_Slice(T &&v)
    {
        using unsigned_slice = views::shape_slc::signed2real_t<dimension_t<T>, _TslicesList>;
        return x_slice<unsigned_slice>(std::forward<T>(v));
    }

    namespace traits
    {

        template <typename T, typename Tslices>
        struct is_bijective<slice_view<T, Tslices>> : std::bool_constant<is_bijective<T>::value && views::shape_slc::is_bijective<Tslices>::value>
        {
        };

        template <typename T, typename Tslices>
        struct is_bijective<const_slice_view<T, Tslices>> : std::bool_constant<is_bijective<T>::value && views::shape_slc::is_bijective<Tslices>::value>
        {
        };

        template <typename T, typename Tslices>
        struct is_contiguous<slice_view<T, Tslices>> : std::bool_constant<is_contiguous<T>::value && views::shape_slc::is_contiguous<Tslices>::value>
        {
        };

        template <typename T, typename Tslices>
        struct is_contiguous<const_slice_view<T, Tslices>> : std::bool_constant<is_contiguous<T>::value && views::shape_slc::is_contiguous<Tslices>::value>
        {
        };

        CPIE_VIEW_TRAITS_DEFINE_KS_T2(slice_view, T, Tslices, slice)
    } // namespace traits

    namespace operators::pipes
    {
        CPIE_MPL_PIPES_DEF_XV_WITH_TARGS(slice, CPIE_MACRO_ARG(concepts::_PieLrange _TslicesList), CPIE_MACRO_ARG(_TslicesList))
        CPIE_MPL_PIPES_DEF_XV_WITH_TARGS(Slice, CPIE_MACRO_ARG(concepts::PieLrange _TslicesList), CPIE_MACRO_ARG(_TslicesList))
    } // namespace operators::pipes
}