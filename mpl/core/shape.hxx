#ifndef CPIE_MPL_SHAPE_HXX
#define CPIE_MPL_SHAPE_HXX

#include "mpl/common_defines.hxx"
#include "mpl/core/idx_sequence.hxx"
#include "mpl/utls/to_string.hxx"
#include "mpl/core/virtual_primary_template/type_name.hxx"

namespace cpie
{
    namespace concepts
    {
        template <typename T>
        concept PieShape = idx_seq::is_dimension_seq_v<T> && idx_seq::is_valid_shape_v<T>;

        /// @brief shape boundary check
        template <typename _Tselect, typename _Tshape>
        concept PieSelect = idx_seq::is_dimension_seq_v<_Tselect> && idx_seq::is_dimension_seq_v<_Tshape> && idx_seq::is_valid_select_v<_Tselect, _Tshape>;

        /// @brief unsigned indices to select operation axis;
        template <typename _Tselect>
        concept PieAxisSelect = idx_seq::is_normalized_axis_seq_v<_Tselect>;

        template <typename T>
        concept PieAshape = idx_seq::is_aselect_seq_v<T> && idx_seq::count_value_v<T, -1> == 1 && idx_seq::count_value_v<T, 0> == 0;

        /// @brief no shape boundary check
        template <typename T>
        concept PieAselect = PieAselectSeq<T>;

        /// @brief signed indices to select operation axis;
        template <typename T>
        concept PieAxisAselect = PieAselectSeq<T>;

    } // namespace concepts

    namespace shape_idx
    {
        // using namespace idx_seq;
        using idx_seq::all2_t;
        using idx_seq::all2_v;
        using idx_seq::axis_v;
        using idx_seq::back_t;
        using idx_seq::back_v;
        using idx_seq::concatenate_t;
        using idx_seq::count_value_t;
        using idx_seq::count_value_v;
        using idx_seq::equal_v;
        using idx_seq::filter_t;
        using idx_seq::find;
        using idx_seq::find_t;
        using idx_seq::find_v;
        using idx_seq::front_t;
        using idx_seq::front_v;
        // using idx_seq::idx_sequence;
        using idx_seq::insert_n_val;
        using idx_seq::insert_n_val_t;
        using idx_seq::insert_nth;
        using idx_seq::insert_nth_t;
        using idx_seq::insert_sort;
        using idx_seq::insert_sort_t;
        using idx_seq::insert_sorted;
        using idx_seq::insert_sorted_t;
        using idx_seq::is_all_zeros_v;
        using idx_seq::is_empty_t;
        using idx_seq::is_empty_v;
        using idx_seq::is_unqiue;
        using idx_seq::is_unqiue_t;
        using idx_seq::is_unqiue_v;
        using idx_seq::is_valid_select_t;
        using idx_seq::is_valid_select_v;
        using idx_seq::is_valid_shape_t;
        using idx_seq::is_valid_shape_v;
        using idx_seq::merge;
        using idx_seq::merge_t;
        using idx_seq::nback_t;
        using idx_seq::nfront_t;
        using idx_seq::nth_t;
        using idx_seq::nth_v;
        using idx_seq::pop_back_t;
        using idx_seq::pop_back_until;
        using idx_seq::pop_back_until_t;
        using idx_seq::pop_front_t;
        using idx_seq::pop_front_until;
        using idx_seq::pop_front_until_t;
        using idx_seq::pop_nback_t;
        using idx_seq::pop_nfront_t;
        using idx_seq::push_back_t;
        using idx_seq::push_front_t;
        using idx_seq::remove_nth_t;
        using idx_seq::reverse_t;
        using idx_seq::set_intersect;
        using idx_seq::set_intersect_t;
        using idx_seq::set_minus;
        using idx_seq::set_minus_t;
        using idx_seq::set_nth;
        using idx_seq::set_nth_t;
        using idx_seq::set_union;
        using idx_seq::set_union_t;
        using idx_seq::sum_t;
        using idx_seq::sum_v;
        using idx_seq::swap;
        using idx_seq::swap_t;
        using idx_seq::u_range_t;
        using idx_seq::u_range_to_t;

        template <t_dimension I, size_t Repeat>
        using repeat = idx_seq::repeat<t_dimension, I, Repeat>;

        template <t_dimension I, size_t Repeat>
        using repeat_t = typename repeat<I, Repeat>::type;

        namespace details
        {
            template <typename _Tshape, typename _Taselect>
            struct normalize_selectionT;

            template <typename _Tshape>
            // shape<> decay_t to shape<1> is not allowed
            struct decayT;

            template <typename _Tshape>
            struct prodT;

            template <typename _Tshape, typename _Tashape>
            struct normalize_shapeT;

            template <typename _Taselect, size_t SZ>
            struct normalize_axis_selectionT;

            template <typename _Tshape, typename _Tselect, size_t Axis = 0>
            struct expand_dimsT;

            //-----------------axis indices begin---------------------------
            template <typename _From, typename _To, size_t SZ>
            struct moveaxisT;

            template <size_t _From, size_t _To, size_t SZ>
            struct swap_axisT;

            template <size_t SZ, bool is_Matrix_T>
            struct axis_transposeT;

            template <typename _Tshape, typename _TAxisSelect>
            struct ReorderT;

            template <typename _Tsrc_shape, typename _Tselect, typename _TAxisSelect>
            struct flipT;

            template <typename _Tsrc_shape, typename Repeats, t_normalized_axis _AXIS>
            struct repeat_axisT;

            template <typename _Tsrc_shape, typename _Select, typename Repeats, t_normalized_axis _AXIS, size_t Basis = 0>
            struct repeat_axis_mappingT;

            template <typename _Tsrc_shape, typename _Ttile>
            struct tile_shapeT;

            template <typename _Tsrc_shape, typename _Select>
            struct tile_mappingT;
            //-----------------axis indices end---------------------------

            template <concepts::PieShape _Tshape>
            struct to_max_selection_idxT;

            template <concepts::PieShape _Tshape>
            struct is_shape_1_T;

            template <typename _TshapeOselect, bool is_Matrix_T>
            struct transposeT;

            template <concepts::PieShape _Tshape0, concepts::PieShape _Tshape1>
            struct shape_equivalentT;

            template <concepts::PieShape _Tshape, typename _Tselet>
            struct map_select_2_linearT;

            template <concepts::PieShape _Tshape, t_dimension I>
            struct map_linear_2_selectT;

            template <typename _TshapeRef, typename _Tshape>
            struct alignl_cropT;

            template <typename _TshapeRef, typename _Tshape>
            struct alignr_cropT;

            template <typename _TshapeRef, typename _Tshape>
            struct alignr_paddingT;

            template <typename _TshapeRef, typename _Tshape>
            struct alignr_padding0T;

            template <typename _TshapeRef, typename _Tshape>
            struct alignl_padding0T;

            template <concepts::PieShape _Tshape0, concepts::PieShape _Tshape1>
            struct is_coveredT;

            template <concepts::PieShape _Tshape0, concepts::PieShape _Tshape1>
            struct broadcasting_shapeT;

            template <typename _Tm_shape, typename _Tselect>
            struct broadcasting_correspondenceT;

            template <concepts::PieShape _Tb_shape, concepts::PieSelect<_Tb_shape> _Tb_select, concepts::PieShape _Tshape>
            struct map_back_broadcasting_selectT;

            /// @brief S0 can broadcasting with S1 ?
            /// @tparam S0 shape0
            /// @tparam S1 shape1
            template <concepts::PieShape S0, concepts::PieShape S1>
            struct is_shape_broadcastingT;
        } // namespace details

        /// @brief shape use indices to represent a numpy like shape;
        /// @tparam _Tindices indices at least have one index  empty indices makes no sense but have zero length idx_sequence
        template <t_dimension... _Tindices>
            requires(sizeof...(_Tindices) != 0)
        using shape = idx_seq::idx_sequence<t_dimension, _Tindices...>;

        /// @brief shape with -1 as one of dims
        template <t_ashape... _Tindices>
            requires(sizeof...(_Tindices) != 0)
        using ashape = idx_seq::idx_sequence<t_ashape, _Tindices...>;

        /// @brief select with unsigned index 对shape进行选择时的索引数组,类型和shape一样用于代码中语义区分
        template <t_dimension... _Tindices>
            requires(sizeof...(_Tindices) != 0)
        using select = idx_seq::idx_sequence<t_dimension, _Tindices...>;

        /// @brief select with unsigned index 对shape axis 进行选择时的索引数组,类型和select一样用于代码中语义区分
        template <t_normalized_axis... _Tindices>
        // requires(sizeof...(_Tindices) != 0)
        using axis_select = idx_seq::idx_sequence<t_normalized_axis, _Tindices...>;

        /// @brief select with signed index
        template <t_aselect... _Tindices>
            requires(sizeof...(_Tindices) != 0)
        using aselect = idx_seq::idx_sequence<t_aselect, _Tindices...>;

        /// @brief select with unsigned index 对shape axis 进行选择时的索引数组,类型和aselect一样用于代码中语义区分
        template <t_aselect... _Tindices>
        // requires(sizeof...(_Tindices) != 0)
        using axis_aselect = idx_seq::idx_sequence<t_aselect, _Tindices...>;

        template <typename _Tshape, typename _Taselect>
        using normalize_selection = details::normalize_selectionT<_Tshape, _Taselect>;

        /// @brief aselect signed indices selection to unsigned indices selection
        /// @tparam _Tshape
        /// @tparam _Taselect
        template <typename _Tshape, typename _Taselect>
        using normalize_selection_t = normalize_selection<_Tshape, _Taselect>::type;

        template <concepts::PieShape S0, concepts::PieShape S1>
        using is_shape_broadcasting_t = details::is_shape_broadcastingT<S0, S1>::type;

        template <concepts::PieShape S0, concepts::PieShape S1>
        inline constexpr bool is_shape_broadcasting_v = is_shape_broadcasting_t<S0, S1>::value;

        template <concepts::PieShape _Tshape>
        using decay_t = typename details::decayT<_Tshape>::type;

        template <concepts::PieShape _Tshape0, concepts::PieShape _Tshape1>
        inline constexpr bool shape_equivalent_v = details::shape_equivalentT<_Tshape0, _Tshape1>::type::value;

        template <typename _Tshape>
        using prod_t = details::prodT<_Tshape>::type;

        template <typename _Tshape>
        inline constexpr auto prod_v = prod_t<_Tshape>::value;

        template <typename _Taselect, size_t SZ>
        using normalize_axis_selection = details::normalize_axis_selectionT<_Taselect, SZ>;

        template <typename _Taselect, size_t SZ>
        using normalize_axis_selection_t = typename normalize_axis_selection<_Taselect, SZ>::type;

        /// @brief expand dimension with 1
        /// @tparam _Tshape
        /// @tparam _Tselect must be sorted first using insert_sort_t;
        template <typename _Tshape, typename _Tselect>
        using expand_dims = details::expand_dimsT<_Tshape, _Tselect>;

        /// @brief expand dimension with 1 //tensor\views\shape_view
        /// @tparam _Tshape
        /// @tparam _Tselect must be sorted first using insert_sort_t;
        template <typename _Tshape, typename _Tselect>
        using expand_dims_t = typename expand_dims<_Tshape, _Tselect>::type;

        template <typename _From, typename _To, size_t SZ>
        using moveaxis = details::moveaxisT<_From, _To, SZ>;

        // tensor\views\transpose
        template <typename _From, typename _To, size_t SZ>
        using moveaxis_t = typename moveaxis<_From, _To, SZ>::type;

        template <size_t _From, size_t _To, size_t SZ>
        using swap_axis = details::swap_axisT<_From, _To, SZ>;

        template <size_t _From, size_t _To, size_t SZ>
        using swap_axis_t = typename swap_axis<_From, _To, SZ>::type;

        template <size_t SZ, bool is_Matrix_T>
        using axis_transpose = details::axis_transposeT<SZ, is_Matrix_T>;

        // tensor\views\transpose
        template <size_t SZ, bool is_Matrix_T>
        using axis_transpose_t = typename axis_transpose<SZ, is_Matrix_T>::type;

        template <typename _Tshape, typename _TAxisSelect>
        using reorder = details::ReorderT<_Tshape, _TAxisSelect>;

        // tensor\views\transpose
        template <typename _Tshape, typename _TAxisSelect>
        using reorder_t = reorder<_Tshape, _TAxisSelect>::type;

        template <typename _Tshape, typename _Tselect, typename _TAxisSelect>
        using flip = details::flipT<_Tshape, _Tselect, _TAxisSelect>;

        // tensor\views\flip
        template <typename _Tshape, typename _Tselect, typename _TAxisSelect>
        using flip_t = typename flip<_Tshape, _Tselect, _TAxisSelect>::type;

        template <typename _Tshape, typename Repeats, t_normalized_axis _AXIS>
        using repeat_axis = details::repeat_axisT<_Tshape, Repeats, _AXIS>;

        // tensor\views\repeat
        template <typename _Tshape, typename Repeats, t_normalized_axis _AXIS>
        using repeat_axis_t = typename repeat_axis<_Tshape, Repeats, _AXIS>::type;

        template <typename _Tshape, typename _Select, typename Repeats, t_normalized_axis _AXIS>
        using repeat_axis_mapping = details::repeat_axis_mappingT<_Tshape, _Select, Repeats, _AXIS>;

        template <typename _Tshape, typename _Select, typename Repeats, t_normalized_axis _AXIS>
        using repeat_axis_mapping_t = typename repeat_axis_mapping<_Tshape, _Select, Repeats, _AXIS>::type;

        template <typename src_shape, typename _Ttile>
        using tile_shape = details::tile_shapeT<src_shape, _Ttile>;

        template <typename src_shape, typename _Ttile>
        using tile_shape_t = typename tile_shape<src_shape, _Ttile>::type;

        template <typename _Tsrc_shape, typename _Select>
        using tile_mapping = details::tile_mappingT<_Tsrc_shape, _Select>;

        template <typename _Tsrc_shape, typename _Select>
        using tile_mapping_t = typename tile_mapping<_Tsrc_shape, _Select>::type;

        template <typename _Tshape, typename _Tashape>
        using normalize_shape = details::normalize_shapeT<_Tshape, _Tashape>;

        template <typename _Tshape, typename _Tashape>
        using normalize_shape_t = typename normalize_shape<_Tshape, _Tashape>::type;

        template <concepts::PieShape _Tshape>
        inline constexpr bool is_shape_1_v = details::is_shape_1_T<_Tshape>::value;

        template <typename _TshapeOselect, bool is_Matrix_T>
        using transpose_t = details::transposeT<_TshapeOselect, is_Matrix_T>::type;

        template <concepts::PieSeq _TshapeRef, concepts::PieSeq _Tshape>
            requires(_TshapeRef::size() < _Tshape::size())
        using alignl_crop_t = typename details::alignl_cropT<_TshapeRef, _Tshape>::type;

        template <concepts::PieSeq _TshapeRef, concepts::PieSeq _Tshape>
            requires(_TshapeRef::size() < _Tshape::size())
        using alignr_crop_t = typename details::alignr_cropT<_TshapeRef, _Tshape>::type;

        template <concepts::PieShape _TshapeRef, concepts::PieShape _Tshape>
            requires(_TshapeRef::size() > _Tshape::size())
        using alignr_padding_t = typename details::alignr_paddingT<_TshapeRef, _Tshape>::type;

        template <concepts::PieShape _TshapeRef, concepts::PieShape _Tshape>
        using alignr_padding0_t = typename details::alignr_padding0T<_TshapeRef, _Tshape>::type;

        template <typename _TshapeRef, typename _Tshape>
            requires(_TshapeRef::size() >= _Tshape::size())
        using alignl_padding0_t = typename details::alignl_padding0T<_TshapeRef, _Tshape>::type;

        template <concepts::PieShape _Tshape0, concepts::PieShape _Tshape1>
        using is_covered_t = typename details::is_coveredT<_Tshape0, _Tshape1>::type;

        /// @brief _Tshape0 > _Tshape1 in all dimension
        /// @tparam _Tshape0
        /// @tparam _Tshape1
        template <concepts::PieShape _Tshape0, concepts::PieShape _Tshape1>
        constexpr bool is_covered_v = is_covered_t<_Tshape0, _Tshape1>::value;

        /// @brief calc broadcasting shape for _Tshape0 with _Tshape1
        /// @tparam _Tshape0
        /// @tparam _Tshape1
        template <concepts::PieShape _Tshape0, concepts::PieShape _Tshape1>
        using broadcasting_shape_t = details::broadcasting_shapeT<_Tshape0, _Tshape1>::type;

        /// @brief corresponding selection of _TshapeRef to _Tselect when broadcasting _TshapeRef and _Tshape
        /// @tparam _TshapeRef
        /// @tparam _Tshape
        /// @tparam _Tselect selection in _Tshape tensor
        template <concepts::PieShape _TshapeRef, concepts::PieShape _Tshape, concepts::PieSelect<_Tshape> _Tselect>
        using broadcasting_correspondence_t = details::broadcasting_correspondenceT<_TshapeRef, _Tselect>::type;

        /// @brief map _Tb_select to selection within _Tshape
        /// @tparam _Tb_shape broadcasting_shape
        /// @tparam _Tb_select selection within _Tb_shape
        /// @tparam _Tshape one of shape produce _Tb_shape
        template <concepts::PieShape _Tb_shape, concepts::PieSelect<_Tb_shape> _Tb_select, concepts::PieShape _Tshape>
        using map_back_broadcasting_select_t = typename details::map_back_broadcasting_selectT<_Tb_shape, _Tb_select, _Tshape>::type;

        /// @brief use _Tselet as indices to select Base in form of 1 dimensional point indix as output;
        /// @tparam _Tselet idx_sequence type  select indices
        /// @tparam _Tshape Base shape type
        template <concepts::PieShape _Tshape, concepts::PieSelect<_Tshape> _Tselet>
        constexpr t_dimension map_select_2_linear_v = details::map_select_2_linearT<_Tshape, _Tselet>::value;

        /// @brief use _Tselet as indices to select Base in form of 1 dimensional point indix as output;
        /// @tparam _Tindices idx_sequence type  select indices
        /// @tparam _Tshape Base shape type
        template <concepts::PieShape _Tshape, t_dimension... _Tindices>
        constexpr t_dimension map_indices_2_linear_v = map_select_2_linear_v<_Tshape, select<_Tindices...>>;

        /// @brief map linear indice K to select type
        /// @tparam _Tshape Base shape type
        /// @tparam K linear indice
        template <concepts::PieShape _Tshape, t_dimension K>
        using map_linear_2_select_t = details::map_linear_2_selectT<_Tshape, K>::type;

        /// @brief shape<M,N,P> to select<M-1,N-1,P-1>  zero based selection range
        /// @tparam _Tshape shape
        template <concepts::PieShape _Tshape>
        using to_max_selection_idx = details::to_max_selection_idxT<_Tshape>::type;

        /// @brief select indices dec by 1
        /// @tparam _Tselet idx_sequence type  select indices
        /// @tparam _Tshape Base shape type
        template <concepts::PieShape _Tshape, typename _Tselet>
        using dec_t = map_linear_2_select_t<_Tshape, map_select_2_linear_v<_Tshape, _Tselet> - 1>;

        /// @brief select indices inc by 1
        /// @tparam _Tselet idx_sequence type  select indices
        /// @tparam _Tshape Base shape type
        template <concepts::PieShape _Tshape, typename _Tselet>
        using inc_t = map_linear_2_select_t<_Tshape, map_select_2_linear_v<_Tshape, _Tselet> + 1>;
    } // namespace idx_shape

    namespace traits
    {
        template <t_dimension... _Tindices>
        struct type_name<shape_idx::shape<_Tindices...>>;
    }
} // namespace cpie

#endif