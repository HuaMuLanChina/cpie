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
            using refer_type = std::conditional_t<concepts::PieView<T>, T, std::add_lvalue_reference_t<T>>;
            using value_type = value_type_t<T>;
            using shape = shape_idx::exp_sub_result_shape_t<base_shape, Sel...>;
            constexpr explicit sub(refer_type v) : _ref{v}
            {
            }

            /// @brief Get a coordinate
            /// @tparam K coordinate to get
            /// @return the coordinate
            CPIE_VIEW_TENSOR_K_GET_DECLARE
            {
                using sel = shape_idx::map_linear_2_select_t<shape, K>;
                using base_sel = std::conditional_t<sizeof...(Sel) == base_shape::size(), base_sel_prefix, shape_idx::concatenate_t<base_sel_prefix, sel>>;
                return cpie::mpl::get<base_sel>(_ref);
            }

            /// @brief Get a coordinate
            /// @tparam K coordinate to get
            /// @return the coordinate
            CPIE_VIEW_TENSOR_KS_GET_DECLARE
            {
                using sel = shape_idx::select<K...>;
                using base_sel = shape_idx::concatenate_t<base_sel_prefix, sel>;
                return cpie::mpl::get<base_sel>(_ref);
            }

            /// @brief Set a coordinate
            /// @tparam K coordinate to set
            CPIE_VIEW_TENSOR_K_SET_DECLARE
            {
                using sel = shape_idx::map_linear_2_select_t<shape, K>;
                // using base_sel = shape_idx::concatenate_t<base_sel_prefix, sel>;
                using base_sel = std::conditional_t<sizeof...(Sel) == base_shape::size(), base_sel_prefix, shape_idx::concatenate_t<base_sel_prefix, sel>>;
                cpie::mpl::set<base_sel>(_ref, v);
            }

            /// @brief Set a coordinate
            /// @tparam K coordinate to set
            CPIE_VIEW_TENSOR_KS_SET_DECLARE
            {
                using sel = shape_idx::select<K...>;
                using base_sel = shape_idx::concatenate_t<base_sel_prefix, sel>;
                cpie::mpl::set<base_sel>(_ref, v);
            }

        private:
            refer_type _ref;
        };

        template <concepts::PieTensorLike T, t_dimension... Sel>
            requires(shape_idx::details::sub_constraintT<dimension_t<T>, shape_idx::select<Sel...>>::type::value)
        class const_sub<T, shape_idx::select<Sel...>>
        {
            using ref_type = sub<const T, shape_idx::select<Sel...>>;

        public:
            using value_type = ref_type::value_type;
            using shape = ref_type::shape;
            constexpr explicit const_sub(const T &v) : _ref{v}
            {
            }

            CPIE_VIEW_CONST_CLS_GET_DEFINE(_ref)

        private:
            sub<const T, shape_idx::select<Sel...>> _ref;
        };
    } // namespace views

    template <concepts::PieDimensionSeq Sel, typename T>
    constexpr auto v_sub(T &&v)
    {
        using NoRefer = std::remove_reference_t<T>;
        return views::sub<NoRefer, Sel>(std::forward<T>(v));
    };

    template <concepts::PieAselectSeq Asel, typename T>
    _NODISCARD constexpr auto v_Sub(T &&v)
    {
        using sub_shape = shape_idx::alignl_crop_t<Asel, dimension_t<T>>;
        return v_sub<shape_idx::normalize_selection_t<sub_shape, Asel>>(std::forward<T>(v));
    }

    template <t_dimension... Sel, typename T>
    constexpr auto v_sub(T &&v)
    {
        return v_sub<shape_idx::select<Sel...>>(std::forward<T>(v));
    }

    template <t_aselect... ISels, typename T>
    _NODISCARD constexpr auto v_Sub(T &&v)
    {
        using Asel = shape_idx::aselect<ISels...>;
        using sub_shape = shape_idx::alignl_crop_t<Asel, dimension_t<T>>;
        return v_sub<shape_idx::normalize_selection_t<sub_shape, Asel>>(std::forward<T>(v));
    }

    template <concepts::PieDimensionSeq Sel, typename T>
    constexpr auto x_sub(T &&v)
    {
        using NoRefer = std::remove_reference_t<T>;
        return views::const_sub<NoRefer, Sel>(std::forward<T>(v));
    }

    template <concepts::PieAselectSeq Asel, typename T>
    _NODISCARD constexpr auto x_Sub(T &&v)
    {
        using sub_shape = shape_idx::alignl_crop_t<Asel, dimension_t<T>>;
        return x_sub<shape_idx::normalize_selection_t<sub_shape, Asel>>(std::forward<T>(v));
    }

    template <t_dimension... Sel, typename T>
    constexpr auto x_sub(T &&v)
    {
        return x_sub<shape_idx::select<Sel...>>(std::forward<T>(v));
    }

    template <t_aselect... ISels, typename T>
    _NODISCARD constexpr auto x_Sub(T &&v)
    {
        using Asel = shape_idx::aselect<ISels...>;
        using sub_shape = shape_idx::alignl_crop_t<Asel, dimension_t<T>>;
        return x_sub<shape_idx::normalize_selection_t<sub_shape, Asel>>(std::forward<T>(v));
    }

    namespace traits
    {
        template <typename T, typename Sel>
        struct is_bijective<sub<T, Sel>> : is_bijective<T>
        {
        };

        template <typename T, typename Sel>
        struct is_bijective<const_sub<T, Sel>> : is_bijective<T>
        {
        };

        template <typename T, typename Sel>
        struct is_contiguous<sub<T, Sel>> : is_contiguous<T>
        {
        };

        template <typename T, typename Sel>
        struct is_contiguous<const_sub<T, Sel>> : is_contiguous<T>
        {
        };

        CPIE_VIEW_TRAITS_DEFINE_KS_T2(sub, T, Sel, sub)
    } // namespace traits

    namespace operators::pipes
    {
        CPIE_MPL_PIPES_DEF_XV_O1_WITH_TARGS(sub,
                                            CPIE_MACRO_ARG(concepts::PieDimensionSeq Sel), CPIE_MACRO_ARG(Sel),
                                            CPIE_MACRO_ARG(t_dimension... Sel), CPIE_MACRO_ARG(Sel...))

        CPIE_MPL_PIPES_DEF_XV_O1_WITH_TARGS(Sub,
                                            CPIE_MACRO_ARG(concepts::PieAselectSeq Asel), CPIE_MACRO_ARG(Asel),
                                            CPIE_MACRO_ARG(t_aselect... ISels), CPIE_MACRO_ARG(ISels...))
    }

} // namespace cpie::mpl