#include "mpl/utls/shape_format.hpp"
#include "mpl/common_types.hpp"
#include "mpl/tensor/views/VIEW_DEFINATION.HXX"

namespace cpie::mpl
{
    namespace shape_idx
    {
        namespace details
        {
            template <typename _Tshape, t_dimension... Sel>
            struct exp_sub_result_shapeT
            {
                using type = std::conditional_t<sizeof...(Sel) == _Tshape::size(), shape_idx::shape<1>, shape_idx::pop_nfront_t<_Tshape, sizeof...(Sel)>>;
            };

            template <typename _Tshape, typename _Tsel>
            struct sub_constraintT
            {
                using test_shape = typename std::conditional_t<_Tshape::size() >= _Tsel::size(), idx_seq::details::NPopBackT<_Tshape, _Tshape::size() - _Tsel::size()>, common::identity_type<_Tshape>>::type;
                using type = shape_idx::is_valid_select_t<_Tsel, test_shape>;
            };

        } // namespace details
    } // namespace shape_idx

    namespace views
    {
        template <concepts::PieTensorLike T, t_dimension... Sel>
            requires(shape_idx::details::sub_constraintT<dimension_t<T>, shape_idx::select<Sel...>>::type::value)
        class sub<T, shape_idx::select<Sel...>>
        {
            using base_shape = dimension_t<T>;
            using base_sel_prefix = shape_idx::select<Sel...>;

        public:
            using value_type = value_type_t<T>;
            using shape = shape_idx::exp_sub_result_shape_t<base_shape, Sel...>;
            constexpr explicit sub(T &v) : _value{v}
            {
            }

            /// @brief Get a coordinate
            /// @tparam K coordinate to get
            /// @return the coordinate
            template <t_dimension K>
            constexpr decltype(auto) get() const
            {
                using sel = shape_idx::map_linear_2_select_t<shape, K>;
                using base_sel = std::conditional_t<sizeof...(Sel) == base_shape::size(), base_sel_prefix, shape_idx::concatenate_t<base_sel_prefix, sel>>;
                return cpie::mpl::get<base_sel>(_value);
            }

            /// @brief Get a coordinate
            /// @tparam K coordinate to get
            /// @return the coordinate
            template <t_dimension... K>
                requires(shape::size() == sizeof...(K)) && (shape::size() > 1)
            constexpr decltype(auto) get() const
            {
                using sel = shape_idx::select<K...>;
                using base_sel = shape_idx::concatenate_t<base_sel_prefix, sel>;
                return cpie::mpl::get<base_sel>(_value);
            }

            /// @brief Set a coordinate
            /// @tparam K coordinate to set
            template <t_dimension K>
            void set(const value_type &v)
            {
                using sel = shape_idx::map_linear_2_select_t<shape, K>;
                // using base_sel = shape_idx::concatenate_t<base_sel_prefix, sel>;
                using base_sel = std::conditional_t<sizeof...(Sel) == base_shape::size(), base_sel_prefix, shape_idx::concatenate_t<base_sel_prefix, sel>>;
                cpie::mpl::set<base_sel>(_value, v);
            }

            /// @brief Set a coordinate
            /// @tparam K coordinate to set
            template <t_dimension... K>
                requires(shape::size() == sizeof...(K)) && (shape::size() > 1)
            void set(const value_type &v)
            {
                using sel = shape_idx::select<K...>;
                using base_sel = shape_idx::concatenate_t<base_sel_prefix, sel>;
                cpie::mpl::set<base_sel>(_value, v);
            }

        private:
            T &_value;
        };

        template <concepts::PieTensorLike T, t_dimension... Sel>
            requires(shape_idx::details::sub_constraintT<dimension_t<T>, shape_idx::select<Sel...>>::type::value)
        class const_sub<T, shape_idx::select<Sel...>>
        {
        public:
            using value_type = value_type_t<T>;
            using shape = shape_idx::exp_sub_result_shape_t<dimension_t<T>, Sel...>;
            constexpr explicit const_sub(const T &v) : _value{v}
            {
            }

            /// @brief Get a coordinate
            /// @tparam K coordinate to get
            /// @return the coordinate
            template <t_dimension K>
            constexpr decltype(auto) get() const
            {
                return _value.template get<K>();
            }

            /// @brief Get a coordinate
            /// @tparam K coordinate to get
            /// @return the coordinate
            template <t_dimension... K>
                requires(shape::size() == sizeof...(K)) && (shape::size() > 1)
            constexpr decltype(auto) get() const
            {
                return _value.template get<K...>();
            }

        private:
            sub<const T, shape_idx::select<Sel...>> _value;
        };

        template <typename T, typename Sel>
        constexpr auto make_sub::make_view(T &v)
        {
            return sub<T, Sel>(v);
        };

        template <typename T, typename Sel>
        constexpr auto make_const_sub::make_view(const T &v)
        {
            return const_sub<T, Sel>(v);
        };
    } // namespace views

    template <t_dimension... Sel, concepts::PieTensorLike T>
    constexpr auto v_sub(T &v)
    {
        return views::make_sub::template make_view<T, shape_idx::select<Sel...>>(v);
    };

    template <typename Sel, concepts::PieTensorLike T>
    constexpr auto v_sub(T &v)
    {
        return views::make_sub::template make_view<T, Sel>(v);
    };

    template <t_dimension... Sel, concepts::PieTensorLike T>
    constexpr auto cv_sub(const T &v)
    {
        return views::make_const_sub::template make_view<T, shape_idx::select<Sel...>>(v);
    };

    template <typename Sel, concepts::PieTensorLike T>
    constexpr auto cv_sub(const T &v)
    {
        return views::make_const_sub::template make_view<T, Sel>(v);
    };

    namespace traits
    {
        template <typename T, typename Sel>
        struct is_contiguous<sub<T, Sel>> : is_contiguous<T>
        {
        };

        template <typename T, typename Sel>
        struct is_contiguous<const_sub<T, Sel>> : is_contiguous<T>
        {
        };

        CPIE_VIEW_TRAITS_DEFINE_KS_T2(sub, T, Sel, sub)
        // CPIE_EXP_TRAITS_DEFINE_KS(
        //     CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS2(sub, CPIE_MACRO_TEMPLATE_ARGS1(T), CPIE_MACRO_TEMPLATE_VAR_ARGS1(Sel)),
        //     CPIE_MACRO_ARG(CPIE_MACRO_TEMPLATE_ARGS_DEC1(T), CPIE_MACRO_TEMPLATE_VAR_NONTYPE_ARGS_DEC1(t_dimension, Sel)),
        //     sub)
    } // namespace traits

} // namespace cpie::mpl