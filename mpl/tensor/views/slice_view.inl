
#include "mpl/utls/shape_format.hpp"
#include "VIEW_DEFINATION.HXX"

namespace cpie
{
    namespace mpl
    {
        namespace views
        {
            /*
            TO DO   shape need review
            >>> b.shape
(           2, 3, 4)
            >>> b[1,2,:].shape
            (4,)
            >>> b[0:1,1:2,:].shape
            (1, 1, 4)
            >>> b[0:1,2,:].shape
            (1, 4)
            >>> b[0:1,1:2,:].shape
            */
            template <concepts::PieTensorLike _TensorLike, typename... _TslicesList>
            class slice_view<_TensorLike, type_list::typelist<_TslicesList...>>
            {
                using slices = type_list::typelist<_TslicesList...>;
                using _base_shape = dimension_t<_TensorLike>;

            public:
                using value_type = value_type_t<_TensorLike>;
                using shape = shape_slc::slice_shape_t<_base_shape, slices>;
                constexpr explicit slice_view(_TensorLike &v) : _value{v}
                {
                }

                /// @brief Get a coordinate
                /// @tparam K coordinate to get
                /// @return the coordinate
                template <t_dimension K>
                constexpr decltype(auto) get() const
                {
                    // shape_idx::map_linear_2_select_t<shape, K> linear index K to select index shape(idx_sequence) within shape
                    // map_slice_i_2_base_i_t transform to original select index shape(idx_sequence) within _base_shape;
                    return cpie::mpl::get<shape_slc::map_slice_i_2_base_i_t<_base_shape, slices, shape_idx::map_linear_2_select_t<shape, K>>>(_value);
                }

                /// @brief Get a coordinate
                /// @tparam K coordinate to get
                /// @return the coordinate
                template <t_dimension... K>
                    requires(shape::size() == sizeof...(K)) && (shape::size() > 1)
                constexpr decltype(auto) get() const
                {
                    return cpie::mpl::get<shape_slc::map_slice_i_2_base_i_t<_base_shape, slices, shape_idx::shape<K...>>>(_value);
                }

                /// @brief Set a coordinate
                /// @tparam K coordinate to set
                template <t_dimension K>
                void set(const value_type &v)
                {
                    cpie::mpl::set<shape_slc::map_slice_i_2_base_i_t<_base_shape, slices, shape_idx::map_linear_2_select_t<shape, K>>>(_value, v);
                }

                /// @brief Set a coordinate
                /// @tparam K coordinate to set
                template <t_dimension... K>
                    requires(shape::size() == sizeof...(K)) && (shape::size() > 1)
                void set(const value_type &v)
                {
                    cpie::mpl::set<shape_slc::map_slice_i_2_base_i_t<_base_shape, slices, shape_idx::shape<K...>>>(_value, v);
                }

            private:
                _TensorLike &_value;
            };

            template <concepts::PieTensorLike _TensorLike, typename... _TslicesList>
            class const_slice_view<_TensorLike, type_list::typelist<_TslicesList...>>
            {
                using slices = type_list::typelist<_TslicesList...>;
                using _base_shape = dimension_t<_TensorLike>;

            public:
                using value_type = value_type_t<_TensorLike>;
                using shape = shape_slc::slice_shape_t<_base_shape, slices>;
                constexpr explicit const_slice_view(const _TensorLike &v) : _value(v) //: _value{v}
                {
                }

                /// @brief Get a coordinate
                /// @tparam K coordinate to get
                /// @return the coordinate
                template <t_dimension K>
                constexpr decltype(auto) get() const
                {
                    return _value.template get<K>();
                    // // shape_idx::map_linear_2_select_t<shape, K> linear index K to select within shape
                    // // map_slice_i_2_base_i_t transform to original select within _base_shape;
                    // return cpie::mpl::get<shape_slc::map_slice_i_2_base_i_t<_base_shape, slices, shape_idx::map_linear_2_select_t<shape, K>>>(_value);
                }

                /// @brief Get a coordinate
                /// @tparam K coordinate to get
                /// @return the coordinate
                template <t_dimension... K>
                    requires(shape::size() == sizeof...(K)) && (shape::size() > 1)
                constexpr decltype(auto) get() const
                {
                    return _value.template get<K...>();
                    // return cpie::mpl::get<shape_slc::map_slice_i_2_base_i_t<_base_shape, slices, shape_idx::shape<K...>>>(_value);
                }

            private:
                slice_view<const _TensorLike, slices> _value;
                // const _TensorLike &_value;
            };

            template <typename _TslicesList, typename _TensorLike>
            constexpr auto make_slice::make_view(_TensorLike &t)
            {
                return slice_view<_TensorLike, _TslicesList>(t);
            };

            template <typename _TslicesList, typename _TensorLike>
            constexpr auto make_const_slice::make_view(const _TensorLike &v)
            {
                return const_slice_view<_TensorLike, _TslicesList>(v);
            };
        } // namespace views

        template <typename _TslicesList, concepts::PieTensorLike _TensorLike>
        constexpr auto v_slice(_TensorLike &v)
        {
            return views::make_slice::template make_view<_TslicesList>(v);
        }

        template <typename _TslicesList, concepts::PieTensorLike _TensorLike>
        constexpr auto cv_slice(const _TensorLike &v)
        {
            return views::make_const_slice::template make_view<_TslicesList>(v);
        }

        namespace traits
        {
            using namespace views;

            template <typename _TensorLike, typename Tslices>
            struct is_contiguous<slice_view<_TensorLike, Tslices>> : std::bool_constant<is_contiguous<_TensorLike>::value && shape_slc::is_contiguous<Tslices>::value>
            {
            };

            template <typename _TensorLike, typename Tslices>
            struct is_contiguous<const_slice_view<_TensorLike, Tslices>> : std::bool_constant<is_contiguous<_TensorLike>::value && shape_slc::is_contiguous<Tslices>::value>
            {
            };

            CPIE_VIEW_TRAITS_DEFINE_KS_T2(slice_view, _TensorLike, Tslices, slice)
        } // namespace traits
    }
}