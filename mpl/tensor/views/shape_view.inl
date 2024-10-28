#include "VIEW_DEFINATION.HXX"

namespace cpie
{
    namespace mpl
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
                template <t_dimension K>
                constexpr decltype(auto) get() const
                {
                    return cpie::mpl::get<K>(_value);
                }

                /// @brief Use indices K to select data
                /// @tparam K indices
                /// @return the data at K
                template <t_dimension... K>
                    requires(shape::size() == sizeof...(K)) && (shape::size() > 1)
                constexpr decltype(auto) get() const
                {
                    return cpie::mpl::get<shape_idx::map_indices_2_linear_v<shape, K...>>(_value);
                }

                /// @brief Set use a flattened linear address K
                /// @tparam K  to get
                template <t_dimension K>
                void set(const value_type &v)
                {
                    cpie::mpl::set<K>(_value, v);
                }

                /// @brief Use indices K to select data
                /// @tparam K indices
                template <t_dimension... K>
                    requires(shape::size() == sizeof...(K)) && (shape::size() > 1)
                void set(const value_type &v)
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
            public:
                using value_type = value_type_t<_TensorLike>;
                using shape = _Tshape;
                constexpr explicit const_shape_view(const _TensorLike &v) : _value{v}
                {
                }

                /// @brief Get use a flattened linear address K
                /// @tparam K  to get
                /// @return the data at K
                template <t_dimension K>
                constexpr decltype(auto) get() const
                {
                    return _value.template get<K>();
                    // return cpie::mpl::get<K>(_value);
                }

                /// @brief Use indices K to select data
                /// @tparam K indices
                /// @return the data at K
                template <t_dimension... K>
                    requires(shape::size() == sizeof...(K)) && (shape::size() > 1)
                constexpr decltype(auto) get() const
                {
                    return _value.template get<K...>();
                    // return cpie::mpl::get<shape_idx::map_indices_2_linear_v<shape, K...>>(_value);
                }

            private:
                // const _TensorLike &_value;
                shape_view<const _TensorLike, _Tshape> _value;
            };

            template <typename _Tshape, typename _TensorLike>
            constexpr auto make_reshape::make_view(_TensorLike &v)
            {
                return shape_view<_TensorLike, _Tshape>(v);
            };

            template <typename _Tshape, typename _TensorLike>
            constexpr auto make_const_reshape::make_view(const _TensorLike &v)
            {
                return const_shape_view<_TensorLike, _Tshape>(v);
            };
        } // namespace views

        template <concepts::PieShape _Tshape, concepts::PieTensorLike _TensorLike>
        constexpr auto v_reshape(_TensorLike &v)
        {
            return views::make_reshape::template make_view<_Tshape>(v);
        }

        template <t_dimension... Indices, concepts::PieTensorLike _TensorLike>
        constexpr auto v_reshape(_TensorLike &v)
        {
            return v_reshape<shape_idx::shape<Indices...>>(v);
        }

        template <concepts::PieShape _Tshape, concepts::PieTensorLike _TensorLike>
        constexpr auto cv_reshape(const _TensorLike &v)
        {
            return views::make_const_reshape::template make_view<_Tshape>(v);
        }

        template <t_dimension... Indices, concepts::PieTensorLike _TensorLike>
        constexpr auto cv_reshape(const _TensorLike &v)
        {
            return cv_reshape<shape_idx::shape<Indices...>>(v);
        }

        namespace traits
        {
            // using namespace views;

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
    }
}
