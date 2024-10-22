#include "VIEW_DEFINATION.HXX"

namespace cpie::mpl
{
    namespace shape_idx
    {
        namespace details
        {
            template <typename _T0, typename _T1, size_t _AXIS>
            struct view_concatenate_result_shapeT
            {
                using type = set_nth_t<_T0, _AXIS, nth_t<_T0, _AXIS>::value + nth_t<_T1, _AXIS>::value>;
            };

        } // namespace details
    }

    namespace views
    {
        template <concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1, size_t _AXIS>
        class concatenate
        {
        private:
            using shape0 = dimension_t<_TensorLike0>;
            using shape1 = dimension_t<_TensorLike1>;

        public:
            using value_type = std::common_type_t<value_type_t<_TensorLike0>, value_type_t<_TensorLike1>>;
            using shape = shape_idx::view_concatenate_result_shape_t<dimension_t<_TensorLike0>, dimension_t<_TensorLike1>, _AXIS>;
            constexpr explicit concatenate(_TensorLike0 &v0, _TensorLike1 &v1) : _value0{v0}, _value1{v1}
            {
            }

            /// @brief Get use a flattened linear address K
            /// @tparam K  to get
            /// @return the data at K
            template <t_dimension K>
            constexpr decltype(auto) get() const
            {
                using sel = shape_idx::map_linear_2_select_t<shape, K>;
                if constexpr (shape_idx::nth_t<sel, _AXIS>::value < shape_idx::nth_t<shape0, _AXIS>::value)
                    return cpie::mpl::get<sel>(_value0);
                else
                    return cpie::mpl::get<shape_idx::set_nth_t<sel, _AXIS, shape_idx::nth_t<sel, _AXIS>::value - shape_idx::nth_t<shape0, _AXIS>::value>>(_value1);
            }

            /// @brief Get use a flattened linear address K
            /// @tparam K  to get
            /// @return the data at K
            template <t_dimension... K>
                requires(shape::size() == sizeof...(K)) && (shape::size() > 1)
            constexpr decltype(auto) get() const
            {
                using sel = shape_idx::select<K...>;
                if constexpr (shape_idx::nth_t<sel, _AXIS>::value < shape_idx::nth_t<shape0, _AXIS>::value)
                    return cpie::mpl::get<K...>(_value0);
                else
                    return cpie::mpl::get<shape_idx::set_nth_t<sel, _AXIS, shape_idx::nth_t<sel, _AXIS>::value - shape_idx::nth_t<shape0, _AXIS>::value>>(_value1);
            }

            /// @brief Set use a flattened linear address K
            /// @tparam K  to get
            template <t_dimension K>
            void set(const value_type &v)
            {
                using sel = shape_idx::map_linear_2_select_t<shape, K>;
                if constexpr (shape_idx::nth_t<sel, _AXIS>::value < shape_idx::nth_t<shape0, _AXIS>::value)
                    cpie::mpl::set<sel>(_value0, v);
                else
                    cpie::mpl::set<shape_idx::set_nth_t<sel, _AXIS, shape_idx::nth_t<sel, _AXIS>::value - shape_idx::nth_t<shape0, _AXIS>::value>>(_value1, v);
            }

            /// @brief Use indices K to select data
            /// @tparam K indices
            template <t_dimension... K>
                requires(shape::size() == sizeof...(K)) && (shape::size() > 1)
            void set(const value_type &v)
            {
                using sel = shape_idx::select<K...>;
                if constexpr (shape_idx::nth_t<sel, _AXIS>::value < shape_idx::nth_t<shape0, _AXIS>::value)
                    cpie::mpl::set<K...>(_value0, v);
                else
                    cpie::mpl::set<shape_idx::set_nth_t<sel, _AXIS, shape_idx::nth_t<sel, _AXIS>::value - shape_idx::nth_t<shape0, _AXIS>::value>>(_value1, v);
            }

        private:
            _TensorLike0 &_value0;
            _TensorLike1 &_value1;
        };

        template <concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1, size_t _AXIS>
        class const_concatenate
        {
        private:
            using shape0 = dimension_t<_TensorLike0>;
            using shape1 = dimension_t<_TensorLike1>;

        public:
            using value_type = std::common_type_t<value_type_t<_TensorLike0>, value_type_t<_TensorLike1>>;
            using shape = shape_idx::view_concatenate_result_shape_t<dimension_t<_TensorLike0>, dimension_t<_TensorLike1>, _AXIS>;
            constexpr explicit const_concatenate(const _TensorLike0 &v0, const _TensorLike1 &v1) : _value(v0, v1) //: _value0{v0}, _value1{v1}
            {
            }

            /// @brief Get use a flattened linear address K
            /// @tparam K  to get
            /// @return the data at K
            template <t_dimension K>
            constexpr decltype(auto) get() const
            {
                return _value.template get<K>();
                // using sel = shape_idx::map_linear_2_select_t<shape, K>;
                // if constexpr (shape_idx::nth_t<sel, _AXIS>::value < shape_idx::nth_t<shape0, _AXIS>::value)
                //     return cpie::mpl::get<sel>(_value0);
                // else
                //     return cpie::mpl::get<shape_idx::set_nth_t<sel, _AXIS, shape_idx::nth_t<sel, _AXIS>::value - shape_idx::nth_t<shape0, _AXIS>::value>>(_value1);
            }

            /// @brief Get use a flattened linear address K
            /// @tparam K  to get
            /// @return the data at K
            template <t_dimension... K>
                requires(shape::size() == sizeof...(K)) && (shape::size() > 1)
            constexpr decltype(auto) get() const
            {
                return _value.template get<K...>();
                // using sel = shape_idx::select<K...>;
                // if constexpr (shape_idx::nth_t<sel, _AXIS>::value < shape_idx::nth_t<shape0, _AXIS>::value)
                //     return cpie::mpl::get<K...>(_value0);
                // else
                //     return cpie::mpl::get<shape_idx::set_nth_t<sel, _AXIS, shape_idx::nth_t<sel, _AXIS>::value - shape_idx::nth_t<shape0, _AXIS>::value>>(_value1);
            }

        private:
            concatenate<const _TensorLike0, const _TensorLike1, _AXIS> _value;
            // const _TensorLike0 &_value0;
            // const _TensorLike1 &_value1;
        };

        template <size_t _AXIS, typename _TensorLike0, typename _TensorLike1>
        constexpr auto make_concatenate::make_view(_TensorLike0 &v0, _TensorLike1 &v1)
        {
            return concatenate<_TensorLike0, _TensorLike1, _AXIS>(v0, v1);
        };

        template <size_t _AXIS, typename _TensorLike0, typename _TensorLike1>
        constexpr auto make_const_concatenate::make_view(const _TensorLike0 &v0, const _TensorLike1 &v1)
        {
            return const_concatenate<_TensorLike0, _TensorLike1, _AXIS>(v0, v1);
        };
    } // namespace views

    template <size_t _AXIS, concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1>
    constexpr auto v_concat(_TensorLike0 &v0, _TensorLike1 &v1)
    {
        return views::make_concatenate::make_view<_AXIS>(v0, v1);
    }

    template <size_t _AXIS, concepts::PieTensorLike _TensorLike0, concepts::PieTensorLike _TensorLike1>
    constexpr auto cv_concat(const _TensorLike0 &cv0, const _TensorLike1 &cv1)
    {
        return views::make_const_concatenate::make_view<_AXIS>(cv0, cv1);
    }

    namespace traits
    {
        // using namespace views;
        template <typename _TensorLike0, typename _TensorLike1, size_t _AXIS>
        struct is_contiguous<concatenate<_TensorLike0, _TensorLike1, _AXIS>> : std::false_type
        {
        };

        template <typename _TensorLike0, typename _TensorLike1, size_t _AXIS>
        struct is_contiguous<const_concatenate<_TensorLike0, _TensorLike1, _AXIS>> : std::false_type
        {
        };

        CPIE_VIEW_TRAITS_DEFINE_KS(
            CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS3(concatenate, CPIE_MACRO_TEMPLATE_ARGS1(_TensorLike0), CPIE_MACRO_TEMPLATE_ARGS1(_TensorLike1), CPIE_MACRO_TEMPLATE_ARGS1(_AXIS)),
            CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CONST_CLS3(concatenate, CPIE_MACRO_TEMPLATE_ARGS1(_TensorLike0), CPIE_MACRO_TEMPLATE_ARGS1(_TensorLike1), CPIE_MACRO_TEMPLATE_ARGS1(_AXIS)),
            CPIE_MACRO_ARG(CPIE_MACRO_TEMPLATE_ARGS_DEC1(_TensorLike0), CPIE_MACRO_TEMPLATE_ARGS_DEC1(_TensorLike1), CPIE_MACRO_TEMPLATE_NONTYPE_ARGS_DEC1(size_t, _AXIS)),
            concat)

    } // namespace traits
} // namespace cpie::mpl
