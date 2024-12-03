#include "mpl/common_defines.hxx"
#include "mpl/common_types.hpp"
#include "mpl/core/idx_sequence.hpp"
#include "mpl/utls/to_string.hpp"
#include "mpl/core/virtual_primary_template/type_name.hpp"

namespace cpie
{
    namespace shape_idx
    {
        namespace details
        {
            template <typename _Tshape, typename _Taselect>
            struct normalize_selectionT;

            template <typename _Tshape, t_axis aHead, t_axis... aIndices>
            struct normalize_selectionT<_Tshape, aselect<aHead, aIndices...>>
            {
                using _front = front_t<_Tshape>;
                using _backs = pop_front_t<_Tshape>;
                using type = push_front_t<typename normalize_selectionT<_backs, aselect<aIndices...>>::type, (aHead >= 0) ? aHead : _front::value + aHead>;
            };

            template <typename _Tshape, t_axis aHead>
            struct normalize_selectionT<_Tshape, aselect<aHead>>
            {
                using _front = front_t<_Tshape>;
                using type = select<(aHead >= 0) ? aHead : _front::value + aHead>;
            };

            template <typename _Tshape>
            // shape<> decay_t to shape<1> is not allowed
            struct decayT
            {
                // shape<1>,shape<1,1,1,1> decay_t to shape<1>
                using _decayed_type = filter_t<_Tshape, common::x_compare_to<t_dimension, 1>::equal_to>;
                using type = std::conditional_t<is_empty_v<_decayed_type>, shape<1>, _decayed_type>;
            };

            template <typename _Tshape>
            struct prodT
            {
            };

            template <t_dimension... _Tindices>
            struct prodT<shape<_Tindices...>>
            {
                using type = std::integral_constant<t_dimension, (... * _Tindices)>;
            };

            template <t_ashape... _Tindices>
            struct prodT<ashape<_Tindices...>>
            {
                using type = std::integral_constant<t_ashape, (... * _Tindices)>;
            };

            template <typename _Tshape, typename _Tashape>
            struct normalize_shapeT
            {
                constexpr static t_axis _pos = find_v<_Tashape, -1>;
                using _new_ashape = set_nth_t<_Tashape, _pos, prodT<_Tshape>::type::value / (-prodT<_Tashape>::type::value)>;
                using type = std::conditional_t<_pos == -1, idx_seq::to_type<_Tashape, t_dimension>, idx_seq::to_type<_new_ashape, t_dimension>>::type;
            };

            template <typename _Taselect, size_t SZ>
            struct normalize_axis_selectionT;

            template <t_axis... aIndices, size_t SZ>
            struct normalize_axis_selectionT<aselect<aIndices...>, SZ>
            {
                using type = select<(aIndices >= 0 ? aIndices : aIndices + SZ)...>;
            };

            template <typename _Tshape, typename _Tselect, size_t Axis>
            struct expand_dimsT
            {
                using type = std::conditional_t<
                    front_v<_Tselect> == Axis,
                    push_front_t<typename expand_dimsT<_Tshape, pop_front_t<_Tselect>, Axis + 1>::type, 1>,
                    push_front_t<typename expand_dimsT<pop_front_t<_Tshape>, _Tselect, Axis + 1>::type, front_v<_Tshape>>>;
            };

            template <t_dimension... Indices, size_t Axis>
            struct expand_dimsT<idx_seq::idx_sequence<t_dimension, Indices...>, idx_seq::idx_sequence<t_dimension>, Axis>
            {
                using type = idx_seq::idx_sequence<t_dimension, Indices...>;
            };

            template <t_dimension... sIndices, size_t Axis>
            struct expand_dimsT<idx_seq::idx_sequence<t_dimension>, idx_seq::idx_sequence<t_dimension, sIndices...>, Axis>
            {
                using type = repeat_t<1, sizeof...(sIndices)>;
            };

            template <typename X, typename Y>
            struct _idx_sequence_cmp1st
            {
                using type = std::bool_constant<(type_list::front_t<X>::value) <= (type_list::front_t<Y>::value)>;
            };

            template <size_t... _fIndices, size_t... _tIndices, size_t SZ>
            struct moveaxisT<idx_seq::idx_sequence<size_t, _fIndices...>, idx_seq::idx_sequence<size_t, _tIndices...>, SZ>
            {
                using _range = u_range_to_t<SZ>;
                using _remains = set_minus_t<_range, idx_seq::idx_sequence<size_t, _fIndices...>>;
                using _mapping = type_list::typelist<type_list::typelist<std::integral_constant<size_t, _tIndices>, std::integral_constant<size_t, _fIndices>>...>;
                using _sorted = type_list::insert_sort_t<_mapping, _idx_sequence_cmp1st>;
                using type = insert_n_val_t<_remains, _sorted>;
            };

            template <size_t _From, size_t _To, size_t SZ>
            struct swap_axisT
            {
                using _range = u_range_to_t<SZ>;
                using type = swap_t<_range, _From, _To>;
            };

            template <size_t SZ, bool is_Matrix_T>
            struct axis_transposeT
            {
                using _range = u_range_to_t<SZ>;
                using type = std::conditional_t<is_Matrix_T, swap_t<_range, axis_v<_range, -2>, axis_v<_range, -1>>, reverse_t<_range>>;
            };

            template <bool is_Matrix_T>
            struct axis_transposeT<1, is_Matrix_T>
            {
                using type = axis_select<0>;
            };

            template <typename _Tshape, typename _TAxisSelect>
            struct ReorderT;

            template <typename _Tshape, t_normalized_axis... axis_select>
            struct ReorderT<_Tshape, idx_seq::idx_sequence<t_normalized_axis, axis_select...>>
            {
                using type = idx_seq::idx_sequence<t_dimension, nth_v<_Tshape, axis_select>...>;
            };

            template <typename _Tshape, typename _Tselect, typename _TAxisSelect>
            struct flipT;

            template <typename _Tshape, typename _Tselect, t_normalized_axis Head, t_normalized_axis... Sel>
            struct flipT<_Tshape, _Tselect, idx_seq::idx_sequence<t_normalized_axis, Head, Sel...>>
            {
                using _flipped = set_nth_t<_Tselect, Head, nth_v<_Tshape, Head> - nth_v<_Tselect, Head> - 1>;
                using type = flipT<_Tshape, _flipped, idx_seq::idx_sequence<t_normalized_axis, Sel...>>::type;
            };

            template <typename _Tsrc_shape, typename _Tselect>
            struct flipT<_Tsrc_shape, _Tselect, idx_seq::idx_sequence<t_normalized_axis>>
            {
                using type = _Tselect;
            };

            template <typename _Tsrc_shape, typename Repeats, t_normalized_axis _AXIS>
            struct repeat_axisT;

            template <typename _Tsrc_shape, size_t R, t_normalized_axis _AXIS>
            struct repeat_axisT<_Tsrc_shape, idx_seq::idx_sequence<size_t, R>, _AXIS>
            {
                using type = set_nth_t<_Tsrc_shape, _AXIS, nth_v<_Tsrc_shape, _AXIS> * R>;
            };

            template <typename _Tsrc_shape, size_t HeadR, size_t... R, t_normalized_axis _AXIS>
                requires(sizeof...(R) + 1 == nth_v<_Tsrc_shape, _AXIS>)
            struct repeat_axisT<_Tsrc_shape, idx_seq::idx_sequence<size_t, HeadR, R...>, _AXIS>
            {
                using type = set_nth_t<_Tsrc_shape, _AXIS, (R + ... + HeadR)>;
            };

            template <typename _Tsrc_shape, typename _Select, typename Repeats, t_normalized_axis _AXIS, size_t Basis>
            struct repeat_axis_mappingT;

            template <typename _Tsrc_shape, typename _Select, size_t R, t_normalized_axis _AXIS, size_t Basis>
            struct repeat_axis_mappingT<_Tsrc_shape, _Select, idx_seq::idx_sequence<size_t, R>, _AXIS, Basis>
            {
                using type = set_nth_t<_Select, _AXIS, Basis>;
            };

            template <typename _Tsrc_shape, typename _Select, size_t HeadR, size_t... R, t_normalized_axis _AXIS, size_t Basis>
            struct repeat_axis_mappingT<_Tsrc_shape, _Select, idx_seq::idx_sequence<size_t, HeadR, R...>, _AXIS, Basis>
            {
                using type = std::conditional_t<(nth_v<_Select, _AXIS> < HeadR),
                                                set_nth<_Select, _AXIS, Basis>,
                                                repeat_axis_mappingT<_Tsrc_shape, set_nth_t<_Select, _AXIS, nth_v<_Select, _AXIS> - HeadR>, idx_seq::idx_sequence<size_t, R...>, _AXIS, Basis + 1>>::type;
            };

            template <typename _Tsrc_shape, typename _Ttile>
            struct tile_shapeT
            {
                using _tile = std::conditional_t<(_Tsrc_shape::size() > _Ttile::size()), alignr_paddingT<_Tsrc_shape, _Ttile>, common::identity_type<_Ttile>>::type;
                using _repeat_shape = std::conditional_t<(_Tsrc_shape::size() < _Ttile::size()), alignr_paddingT<_Ttile, _Tsrc_shape>, common::identity_type<_Tsrc_shape>>::type;
                using type = merge_t<_repeat_shape, _tile, std::multiplies>;
            };

            template <typename _Tsrc_shape, typename _Select>
            struct tile_mappingT
            {
                using _trim_select = std::conditional_t<(_Tsrc_shape::size() < _Select::size()), alignr_cropT<_Tsrc_shape, _Select>, common::identity_type<_Select>>::type;
                using type = merge_t<_trim_select, _Tsrc_shape, std::modulus>;
            };

            template <concepts::PieShape _Tshape>
            struct to_max_selection_idxT;

            template <t_dimension... _Tindices>
            struct to_max_selection_idxT<shape<_Tindices...>>
            {
                using type = shape<(_Tindices - 1)...>;
            };

            // template <t_dimension Last>
            // struct to_max_selection_idxT<shape<Last>>
            // {
            //     using type = shape<Last - 1>;
            // };

            template <concepts::PieShape _Tshape>
            struct is_shape_1_T : std::false_type
            {
            };

            template <typename _TshapeOselect>
            struct transposeT<_TshapeOselect, false>
            {
                using type = reverse_t<_TshapeOselect>;
            };

            template <typename _TshapeOselect>
            struct transpose_matrixT
            {
                using type = concatenate_t<pop_nback_t<_TshapeOselect, 2>, reverse_t<nback_t<_TshapeOselect, 2>>>;
            };

            template <typename _TshapeOselect>
            struct transposeT<_TshapeOselect, true>
            {
                using type = std::conditional_t<_TshapeOselect::size() < 2, common::identity_type<_TshapeOselect>, transpose_matrixT<_TshapeOselect>>::type;
            };

            template <concepts::PieShape _Tshape0, concepts::PieShape _Tshape1>
            struct shape_equivalentT
            {
                using _d0 = typename decayT<_Tshape0>::type;
                using _d1 = typename decayT<_Tshape1>::type;
                using type = idx_seq::details::All2T<_d0, _d1, std::equal_to>::type;
            };

            template <>
            struct is_shape_1_T<shape<1>> : std::true_type
            {
            };

            template <concepts::PieShape _Tshape, typename _Tselet>
            struct map_select_2_linearT
            {
            };

            template <concepts::PieShape _Tshape, t_dimension _FirstI, t_dimension... _Indices>
            struct map_select_2_linearT<_Tshape, select<_FirstI, _Indices...>>
            {
                using _remove_first_shape = pop_front_t<_Tshape>;
                static constexpr t_dimension value = _FirstI * prodT<_remove_first_shape>::type::value + map_select_2_linearT<_remove_first_shape, select<_Indices...>>::value;
            };

            template <concepts::PieShape _Tshape, t_dimension _Last>
            struct map_select_2_linearT<_Tshape, select<_Last>>
            {
                static constexpr t_dimension value = _Last;
            };

            template <concepts::PieShape _Tshape, t_dimension I>
            struct map_linear_2_selectT
            {
                using _remove_first_shape = pop_front_t<_Tshape>;
                using type = push_front_t<typename map_linear_2_selectT<_remove_first_shape, I % prodT<_remove_first_shape>::type::value>::type, I / prodT<_remove_first_shape>::type::value>;
            };

            template <t_dimension idx, t_dimension I>
            struct map_linear_2_selectT<shape<idx>, I>
            {
                using type = shape<I>;
            };

            template <typename _TshapeRef, typename _Tshape>
            struct alignl_cropT
            {
                using type = pop_nback_t<_Tshape, _Tshape::size() - _TshapeRef::size()>;
            };

            template <typename _TshapeRef, typename _Tshape>
            struct alignr_cropT
            {
                using type = pop_nfront_t<_Tshape, _Tshape::size() - _TshapeRef::size()>;
            };

            template <typename _TshapeRef, typename _Tshape>
            struct alignr_paddingT
            {
                using fronts = repeat_t<1, _TshapeRef::size() - _Tshape::size()>;
                using type = concatenate_t<fronts, _Tshape>;
            };

            template <typename _TshapeRef, typename _Tshape>
            struct alignr_padding0T
            {
                using fronts = repeat_t<0, _TshapeRef::size() - _Tshape::size()>;
                using type = concatenate_t<fronts, _Tshape>;
            };

            template <typename _TshapeRef, typename _Tshape>
            struct alignl_padding0T
            {
                using backs = repeat_t<0, _TshapeRef::size() - _Tshape::size()>;
                using type = concatenate_t<_Tshape, backs>;
            };

            template <concepts::PieShape _Tshape0, concepts::PieShape _Tshape1>
            struct is_coveredT
            {

                using type = std::bool_constant<((_Tshape0::size() >= _Tshape1::size()) && all2_v<pop_nfront_t<_Tshape0, _Tshape0::size() - _Tshape1::size()>, _Tshape1, common::x_compare_to_x<t_dimension, t_dimension>::greater_equal>)>;
            };

            template <concepts::PieShape _Tshape0, concepts::PieShape _Tshape1>
            struct broadcasting_shapeT
            {
                using _back0 = back_t<_Tshape0>;
                using _back1 = back_t<_Tshape1>;
                using _broadcasting_d = std::conditional_t<_back0::value != 1, _back0, _back1>;
                using type = push_back_t<typename broadcasting_shapeT<pop_back_t<_Tshape0>, pop_back_t<_Tshape1>>::type, _broadcasting_d::value>;
            };

            template <t_dimension Idx0, t_dimension Idx1>
            struct broadcasting_shapeT<shape<Idx0>, shape<Idx1>>
            {
                using type = std::conditional_t<Idx0 != 1, shape<Idx0>, shape<Idx1>>;
            };

            template <t_dimension... Heads0, t_dimension Idx1>
            struct broadcasting_shapeT<shape<Heads0...>, shape<Idx1>>
            {
                using type = std::conditional_t<Idx1 == 1, shape<Heads0...>, push_back_t<pop_back_t<shape<Heads0...>>, Idx1>>;
            };

            template <t_dimension Idx0, t_dimension... Heads1>
            struct broadcasting_shapeT<shape<Idx0>, shape<Heads1...>>
            {
                using type = std::conditional_t<Idx0 == 1, shape<Heads1...>, push_back_t<pop_back_t<shape<Heads1...>>, Idx0>>;
            };

            template <typename _TshapeRef, typename _Tselect>
            struct broadcasting_correspondenceT
            {
                using mback = back_t<_TshapeRef>;
                using back = back_t<_Tselect>;
                using ele = std::conditional_t<mback::value == 1, std::integral_constant<t_dimension, 0>, back>;
                using type = push_back_t<typename broadcasting_correspondenceT<pop_back_t<_TshapeRef>, pop_back_t<_Tselect>>::type, ele::value>;
            };

            template <t_dimension Head, t_dimension... selIndices>
            struct broadcasting_correspondenceT<shape<Head>, select<selIndices...>>
            {
                using back = back_t<select<selIndices...>>;
                using type = std::conditional_t<Head == 1, select<0>, select<back::value>>;
            };

            template <t_dimension... mIndices>
            struct broadcasting_correspondenceT<shape<mIndices...>, idx_seq::idx_sequence<t_dimension>>
            {
                using type = repeat_t<0, sizeof...(mIndices)>;
            };

            template <concepts::PieShape _Tb_shape, concepts::PieSelect<_Tb_shape> _Tb_select, concepts::PieShape _Tshape>
            struct map_back_broadcasting_selectT
            {
                using _b_sel_back = back_t<_Tb_select>;
                using _back = back_t<_Tshape>;
                using _D = std::conditional_t<_back::value == 1, std::integral_constant<t_dimension, 0>, _b_sel_back>;
                using type = push_back_t<typename map_back_broadcasting_selectT<pop_back_t<_Tb_shape>, pop_back_t<_Tb_select>, pop_back_t<_Tshape>>::type, _D::value>;
            };

            template <concepts::PieShape _Tb_shape, t_dimension... _Ib_Idxs, t_dimension Idx>
            struct map_back_broadcasting_selectT<_Tb_shape, select<_Ib_Idxs...>, shape<Idx>>
            {
                using type = std::conditional_t<Idx == 1, select<0>, select<back_t<select<_Ib_Idxs...>>::value>>;
            };

            template <concepts::PieShape S0, concepts::PieShape S1>
            struct is_shape_broadcastingT
            {
                using back0 = back_t<S0>;
                using back1 = back_t<S1>;
                using type = std::bool_constant<(back0::value == 1 || back1::value == 1 || back0::value == back1::value) && is_shape_broadcastingT<pop_back_t<S0>, pop_back_t<S1>>::type::value>;
            };

            template <t_dimension... Heads0, t_dimension Idx1>
            struct is_shape_broadcastingT<shape<Heads0...>, shape<Idx1>>
            {
                using type = std::bool_constant<back_t<shape<Heads0...>>::value == 1 || Idx1 == 1 || back_t<shape<Heads0...>>::value == Idx1>;
            };

            template <t_dimension Idx0, t_dimension... Heads1>
            struct is_shape_broadcastingT<shape<Idx0>, shape<Heads1...>>
            {
                using type = std::bool_constant<Idx0 == 1 || back_t<shape<Heads1...>>::value == 1 || Idx0 == back_t<shape<Heads1...>>::value>;
            };

            template <t_dimension Idx0, t_dimension Idx1>
            struct is_shape_broadcastingT<shape<Idx0>, shape<Idx1>>
            {
                using type = std::bool_constant<Idx0 == 1 || Idx1 == 1 || Idx0 == Idx1>;
            };

        } // namespace details
    } // namespace idx_shape

    namespace traits
    {
        template <t_dimension... _Tindices>
        struct type_name<shape_idx::shape<_Tindices...>>
        {
            inline constexpr static const std::string name()
            {
                const std::string a = (... + (utls::itos<_Tindices>() + ","));
                const std::string b = "(" + a.substr(0, a.size() - 1) + ")";
                return b;
            }
        };

        template <t_aselect... _Tindices>
        struct type_name<shape_idx::aselect<_Tindices...>>
        {
            inline constexpr static const std::string name()
            {
                const std::string a = (... + (utls::itos<_Tindices>() + ","));
                const std::string b = "(" + a.substr(0, a.size() - 1) + ")";
                return b;
            }
        };
    }
} // namespace cpie