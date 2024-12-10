#include "shape.hpp"
#include "type_list.hpp"
#include "mpl/common_types.hpp"

namespace cpie::views::shape_slc::details
{
    struct slice_defaultT
    {
        static constexpr bool is_bijective = true;
        static constexpr bool is_contiguous = true;
    };

    template <t_dimension _From, t_dimension _To, t_astep _Step>
    struct sliceT<std::integral_constant<t_dimension, _From>, std::integral_constant<t_dimension, _To>, std::integral_constant<t_astep, _Step>>
    {
        static constexpr bool is_bijective = true;
        static constexpr bool is_contiguous = false;
        _NODISCARD static constexpr size_t size() noexcept
        {
            return _Step > 0 ? (_To - _From - 1) / _Step + 1 : (_From - _To - 1) / (-_Step) + 1;
        }
    };

    template <t_dimension _From, t_dimension _To>
    struct sliceT<std::integral_constant<t_dimension, _From>, std::integral_constant<t_dimension, _To>, std::integral_constant<t_astep, 1>>
    {
        static constexpr bool is_bijective = true;
        static constexpr bool is_contiguous = true;
        _NODISCARD static constexpr size_t size() noexcept
        {
            return (_To - _From);
        }
    };

    template <t_dimension _From>
    struct sliceT<std::integral_constant<t_dimension, _From>, void, void>
    {
        static constexpr bool is_bijective = true;
        static constexpr bool is_contiguous = true;
        _NODISCARD static constexpr size_t size() noexcept
        {
            return 1;
        }
    };

    template <t_dimension... _Indices>
    struct sliceT<idx_seq::idx_sequence<t_dimension, _Indices...>, void, void>
    {
        static constexpr bool is_bijective = false;
        static constexpr bool is_contiguous = false; // to do : is_contigous_sequence ?
        _NODISCARD static constexpr size_t size() noexcept
        {
            return sizeof...(_Indices);
        }
    };

    template <typename _Tslice>
    struct is_default_sliceT
    {
        using type = std::false_type;
    };

    template <>
    struct is_default_sliceT<slice_defaultT>
    {
        using type = std::true_type;
    };

    template <typename _Tslice>
    struct is_signed_sliceT : is_default_sliceT<_Tslice>
    {
    };

    template <t_aselect _From, t_aselect _To, t_astep _Step>
    struct is_signed_sliceT<sliceT<std::integral_constant<t_aselect, _From>,
                                   std::integral_constant<t_aselect, _To>,
                                   std::integral_constant<t_astep, _Step>>>
    {
        using type = std::true_type;
    };

    template <t_aselect _From>
    struct is_signed_sliceT<sliceT<std::integral_constant<t_aselect, _From>,
                                   void,
                                   void>>
    {
        using type = std::true_type;
    };

    template <t_aselect... _Indices>
    struct is_signed_sliceT<sliceT<idx_seq::idx_sequence<t_aselect, _Indices...>,
                                   void,
                                   void>>
    {
        using type = std::true_type;
    };

    template <typename _Tslice>
    struct is_unsigned_sliceT : is_default_sliceT<_Tslice>
    {
    };

    template <t_dimension _From, t_dimension _To, t_astep _Step>
    struct is_unsigned_sliceT<sliceT<std::integral_constant<t_dimension, _From>,
                                     std::integral_constant<t_dimension, _To>,
                                     std::integral_constant<t_astep, _Step>>>
    {
        using type = std::true_type;
    };

    template <t_dimension _From>
    struct is_unsigned_sliceT<sliceT<std::integral_constant<t_dimension, _From>,
                                     void,
                                     void>>
    {
        using type = std::true_type;
    };

    template <t_dimension... _Indices>
    struct is_unsigned_sliceT<sliceT<idx_seq::idx_sequence<t_dimension, _Indices...>,
                                     void,
                                     void>>
    {
        using type = std::true_type;
    };

    //-----------------------------------------
    template <typename List>
    struct is_lrangesT
    {
        using _is_signed = type_list::transform_t<List, is_signed_sliceT>;
        using type = type_list::all_t<_is_signed>;
    };

    template <typename List>
    struct _is_lrangesT
    {
        using _is_unsigned = type_list::transform_t<List, is_unsigned_sliceT>;
        using type = type_list::all_t<_is_unsigned>;
    };
    //-----------------------------------------

    template <typename _Tsliceslist>
    struct is_bijectiveT : std::false_type
    {
    };

    template <typename... _Tslices>
    struct is_bijectiveT<type_list::typelist<_Tslices...>>
        : std::bool_constant<(_Tslices::is_bijective && ...)>
    {
    };

    template <typename _Tsliceslist>
    struct is_contiguousT : std::false_type
    {
    };

    template <typename _Tslices_head, typename... _Tslices_tails>
    struct is_contiguousT<type_list::typelist<_Tslices_head, _Tslices_tails...>>
        : std::bool_constant<
              _Tslices_head::is_contiguous &&
              type_list::accumulate<
                  type_list::typelist<_Tslices_tails...>,
                  type_list::accumulate_func<slice_defaultT>::all,
                  type_list::accumulate_func<slice_defaultT>::Iall>::value>
    {
    };

    template <typename _Tslice>
    struct is_contiguousT<type_list::typelist<_Tslice>>
        : std::bool_constant<_Tslice::is_contiguous>
    {
    };

    //-----------------------------------------------------
    template <t_dimension... Idx>
    struct dimension_idx_2_slicesT
    {
    };

    template <t_dimension IHead, t_dimension... ITails>
    struct dimension_idx_2_slicesT<IHead, ITails...>
    {
        using _slice = sliceT<
            std::integral_constant<t_dimension, IHead>,
            std::integral_constant<t_dimension, IHead + 1>,
            std::integral_constant<t_astep, 1>>;
        using type = type_list::push_front_t<typename dimension_idx_2_slicesT<ITails...>::type, _slice>;
    };

    template <t_dimension ILast>
    struct dimension_idx_2_slicesT<ILast>
    {
        using _slice = sliceT<
            std::integral_constant<t_dimension, ILast>,
            std::integral_constant<t_dimension, ILast + 1>,
            std::integral_constant<t_astep, 1>>;
        using type = type_list::typelist<_slice>;
    };

    template <t_aselect... Idx>
    struct aselect_idx_2_slicesT;

    template <t_aselect IHead, t_aselect... ITails>
    struct aselect_idx_2_slicesT<IHead, ITails...>
    {
        using _slice = sliceT<
            std::integral_constant<t_aselect, IHead>,
            std::integral_constant<t_aselect, IHead + 1>,
            std::integral_constant<t_astep, 1>>;
        using type = type_list::push_front_t<typename aselect_idx_2_slicesT<ITails...>::type, _slice>;
    };

    template <t_aselect ILast>
    struct aselect_idx_2_slicesT<ILast>
    {
        using _slice = sliceT<
            std::integral_constant<t_aselect, ILast>,
            std::integral_constant<t_aselect, ILast + 1>,
            std::integral_constant<t_astep, 1>>;
        using type = type_list::typelist<_slice>;
    };
    //-----------------------------------------------------

    template <typename TselectORaselect>
    struct select_2_slicesT;

    template <t_dimension... Idx>
    struct select_2_slicesT<shape_idx::select<Idx...>>
    {
        using type = typename dimension_idx_2_slicesT<Idx...>::type;
    };

    template <t_aselect... Idx>
    struct select_2_slicesT<shape_idx::aselect<Idx...>>
    {
        using type = typename aselect_idx_2_slicesT<Idx...>::type;
    };

    //-----------------------------------------------------
    template <typename TselectORaselect>
    struct select_2_lidxT;

    template <t_dimension... Idx>
    struct select_2_lidxT<shape_idx::select<Idx...>>
    {
        using type = _lranges<_lidx1<Idx>...>;
    };

    template <t_aselect... Idx>
    struct select_2_lidxT<shape_idx::aselect<Idx...>>
    {
        using type = lranges<lidx1<Idx>...>;
    };

    //-----------------------------------------------------
    template <typename Tshape, typename Tselect>
    struct slice_selectT
    {
        using _fronts = typename select_2_slicesT<Tselect>::type;
        using _backs = type_list::repeat_t<slice_defaultT, Tshape::size() - Tselect::size()>;
        using type = type_list::concatenate_t<_fronts, _backs>;
    };

    //-----------------------------------------------------

    template <typename Tshape, typename Tselect>
    struct slice_select_rT
    {
        using _fronts = type_list::repeat_t<slice_defaultT, Tshape::size() - Tselect::size()>;
        using _backs = typename select_2_slicesT<Tselect>::type;
        using type = type_list::concatenate_t<_fronts, _backs>;
    };

    //-----------------------------------------------------
    template <typename Tshape, typename Fsel, typename Bsel>
    struct slice_select_mT
    {
        using _sel_all = type_list::repeat_t<slice_defaultT, Tshape::size() - Fsel::size() - Bsel::size()>;
        using _front_sel = select_2_lidxT<Fsel>::type;
        using _back_sel = select_2_lidxT<Bsel>::type;
        using type = type_list::concatenate_t<type_list::concatenate_t<_front_sel, _sel_all>, _back_sel>;
    };

    //-----------------------------------------------------

    template <typename Tshape, t_dimension... Iselect>
    struct _slice_idxT
    {
        using _fronts = typename dimension_idx_2_slicesT<Iselect...>::type;
        using _backs = type_list::repeat_t<slice_defaultT, Tshape::size() - sizeof...(Iselect)>;
        using type = type_list::concatenate_t<_fronts, _backs>;
    };

    template <typename Tshape, t_aselect... Iselect>
    struct slice_idxT
    {
        using _fronts = typename aselect_idx_2_slicesT<Iselect...>::type;
        using _backs = type_list::repeat_t<slice_defaultT, Tshape::size() - sizeof...(Iselect)>;
        using type = type_list::concatenate_t<_fronts, _backs>;
    };
    //-----------------------------------------------------

    template <typename Tshape, t_dimension... Iselect>
    struct _slice_idx_rT
    {
        using _fronts = type_list::repeat_t<slice_defaultT, Tshape::size() - sizeof...(Iselect)>;
        using _backs = typename dimension_idx_2_slicesT<Iselect...>::type;
        using type = type_list::concatenate_t<_fronts, _backs>;
    };

    template <typename Tshape, t_aselect... Iaselect>
    struct slice_idx_rT
    {
        using _fronts = type_list::repeat_t<slice_defaultT, Tshape::size() - sizeof...(Iaselect)>;
        using _backs = typename aselect_idx_2_slicesT<Iaselect...>::type;
        using type = type_list::concatenate_t<_fronts, _backs>;
    };

    //-----------------------------------------------------
    template <typename Tshape, typename _Tslices>
    struct signed_slice2real_sliceT;

    template <t_dimension _Tshape_head, t_dimension... _Tshape_tails,
              t_aselect _From, t_aselect _To, t_astep _Step, typename... _Tslice_tails>
    struct signed_slice2real_sliceT<
        shape_idx::shape<_Tshape_head, _Tshape_tails...>,
        type_list::typelist<sliceT<
                                std::integral_constant<t_aselect, _From>,
                                std::integral_constant<t_aselect, _To>,
                                std::integral_constant<t_astep, _Step>>,
                            _Tslice_tails...>>
    {
        using _nextshape = shape_idx::shape<_Tshape_tails...>;
        using _nextslice = type_list::typelist<_Tslice_tails...>;
        using _backs = signed_slice2real_sliceT<_nextshape, _nextslice>::type;
        using _slice = sliceT<std::integral_constant<t_dimension, (_From >= 0) ? _From : _Tshape_head + _From>,
                              std::integral_constant<t_dimension, (_To >= 0) ? _To : _Tshape_head + _To>,
                              std::integral_constant<t_astep, _Step>>;
        using type = type_list::push_front_t<_backs, _slice>;
    };

    template <t_dimension _Tshape_head,
              t_aselect _From, t_aselect _To, t_astep _Step>
    struct signed_slice2real_sliceT<
        shape_idx::shape<_Tshape_head>,
        type_list::typelist<sliceT<
            std::integral_constant<t_aselect, _From>,
            std::integral_constant<t_aselect, _To>,
            std::integral_constant<t_astep, _Step>>>>
    {
        constexpr static t_dimension From = (_From >= 0) ? _From : _Tshape_head + _From;
        constexpr static t_dimension To = (_To >= 0) ? _To : _Tshape_head + _To;
        using _slice = sliceT<std::integral_constant<t_dimension, (_From >= 0) ? _From : _Tshape_head + _From>,
                              std::integral_constant<t_dimension, (_To >= 0) ? _To : _Tshape_head + _To>,
                              std::integral_constant<t_astep, _Step>>;
        using type = type_list::typelist<_slice>;
    };

    template <t_dimension _Tshape_head, t_dimension... _Tshape_tails,
              typename... _Tslice_tails>
    struct signed_slice2real_sliceT<
        shape_idx::shape<_Tshape_head, _Tshape_tails...>,
        type_list::typelist<slice_defaultT, _Tslice_tails...>>
    {
        using _nextshape = shape_idx::shape<_Tshape_tails...>;
        using _nextslice = type_list::typelist<_Tslice_tails...>;
        using _backs = signed_slice2real_sliceT<_nextshape, _nextslice>::type;
        using type = type_list::push_front_t<_backs, slice_defaultT>;
    };

    template <t_dimension _Tshape_head>
    struct signed_slice2real_sliceT<
        shape_idx::shape<_Tshape_head>,
        type_list::typelist<slice_defaultT>>
    {
        using type = type_list::typelist<slice_defaultT>;
    };

    template <t_dimension _Tshape_head, t_dimension... _Tshape_tails,
              t_aselect... _Indices,
              typename... _Tslice_tails>
    struct signed_slice2real_sliceT<
        shape_idx::shape<_Tshape_head, _Tshape_tails...>,
        type_list::typelist<sliceT<
                                idx_seq::idx_sequence<t_aselect, _Indices...>,
                                void,
                                void>,
                            _Tslice_tails...>>
    {
        using _nextshape = shape_idx::shape<_Tshape_tails...>;
        using _nextslice = type_list::typelist<_Tslice_tails...>;
        using _backs = signed_slice2real_sliceT<_nextshape, _nextslice>::type;
        using _seq = idx_seq::idx_sequence<t_dimension, ((_Indices >= 0) ? _Indices : _Tshape_head + _Indices)...>;
        using _slice = sliceT<_seq, void, void>;
        using type = type_list::push_front_t<_backs, _slice>;
    };

    template <t_dimension _Tshape_head,
              t_aselect... _Indices>
    struct signed_slice2real_sliceT<
        shape_idx::shape<_Tshape_head>,
        type_list::typelist<sliceT<
            idx_seq::idx_sequence<t_aselect, _Indices...>,
            void,
            void>>>
    {
        using _seq = idx_seq::idx_sequence<t_dimension, ((_Indices >= 0) ? _Indices : _Tshape_head + _Indices)...>;
        using _slice = sliceT<_seq, void, void>;
        using type = type_list::typelist<_slice>;
    };

    template <t_dimension _Tshape_head, t_dimension... _Tshape_tails,
              t_aselect _From,
              typename... _Tslice_tails>
    struct signed_slice2real_sliceT<
        shape_idx::shape<_Tshape_head, _Tshape_tails...>,
        type_list::typelist<sliceT<
                                std::integral_constant<t_aselect, _From>, void, void>,
                            _Tslice_tails...>>
    {
        using _nextshape = shape_idx::shape<_Tshape_tails...>;
        using _nextslice = type_list::typelist<_Tslice_tails...>;
        using _backs = signed_slice2real_sliceT<_nextshape, _nextslice>::type;
        using _cont = std::integral_constant<t_dimension, (_From >= 0 ? _From : _Tshape_head + _From)>;
        using _slice = sliceT<_cont, void, void>;
        using type = type_list::push_front_t<_backs, _slice>;
    };

    template <t_dimension _Tshape_head,
              t_aselect _From>
    struct signed_slice2real_sliceT<
        shape_idx::shape<_Tshape_head>,
        type_list::typelist<sliceT<std::integral_constant<t_aselect, _From>, void, void>>>
    {
        using _cont = std::integral_constant<t_dimension, (_From >= 0 ? _From : _Tshape_head + _From)>;
        using _slice = sliceT<_cont, void, void>;
        using type = type_list::typelist<_slice>;
    };

    template <typename Tshape, typename _Tslices, bool is_signed>
    struct slice_shapeT;

    template <typename Tshape, typename _Tslices>
    struct slice_shapeT<Tshape, _Tslices, true>
    {
        using unsigned_slices = signed_slice2real_sliceT<Tshape, _Tslices>::type;
        using type = slice_shapeT<Tshape, unsigned_slices, false>::type;
    };

    template <typename Tshape, typename _Tslice_head, typename... _Tslice_tails>
    struct slice_shapeT<Tshape, type_list::typelist<_Tslice_head, _Tslice_tails...>, false>
    {
        using _recursive = typename slice_shapeT<idx_seq::pop_front_t<Tshape>, type_list::typelist<_Tslice_tails...>, false>::type;
        using type = shape_idx::push_front_t<_recursive, _Tslice_head::size()>;
    };

    /*!
    \brief specialize for sliceT<std::integral_constant<t_dimension, _From>, void, void>
    */
    template <typename Tshape, t_dimension _From, typename... _Tslice_tails>
    struct slice_shapeT<Tshape, type_list::typelist<sliceT<std::integral_constant<t_dimension, _From>, void, void>, _Tslice_tails...>, false>
    {
        using _type = typename slice_shapeT<idx_seq::pop_front_t<Tshape>, type_list::typelist<_Tslice_tails...>, false>::type;
        using type = std::conditional_t<std::is_same_v<idx_seq::idx_sequence<t_dimension>, _type>, shape_idx::shape<1>, _type>;
    };

    /*!
    \brief specialize for slice_default to select all elements as it is was;
    \details slicing
    \tparam _Tshape_head
    \tparam _Tshape_tails
    \tparam _Tslice_tails
    */
    template <t_dimension _Tshape_head, t_dimension... _Tshape_tails, typename... _Tslice_tails>
    struct slice_shapeT<idx_seq::idx_sequence<t_dimension, _Tshape_head, _Tshape_tails...>, type_list::typelist<slice_defaultT, _Tslice_tails...>, false>
    {
        using _recursive = typename slice_shapeT<idx_seq::idx_sequence<t_dimension, _Tshape_tails...>, type_list::typelist<_Tslice_tails...>, false>::type;
        using type = shape_idx::push_front_t<_recursive, _Tshape_head>;
    };

    template <>
    struct slice_shapeT<idx_seq::idx_sequence<t_dimension>, type_list::typelist<>, false>
    {
        using type = idx_seq::idx_sequence<t_dimension>;
    };

    /*!
    \brief 对Tshape进行Tslices切片后进行Tselect访问 map_slice_i_2_base_i_t::type是相对于原数据的Tselect
    \details
    // Tshape = <4,2,3> Tslices = <1,3,1>,<1,2,3>,[0,2,2,1] to slice_shape_t<slices>::type=shape<2,1,4> with Tselect = <1,0,2>  select Tshape with <2,1,2>
    //[0,1,2,3]               [0,1]                 [0,1,2]         Tshape   shape range [0,4) [0,2) [0,3)
    //  [1,2]=slice<1,3,1>      [1]=slice<1,2,3>  as[0,2,2,1]       sliced range
    //     1                     0                       2          Tselect = <1,0,2>
    //     *=2                   *=1                     *=2
    //
    in numpy like:
        >>> a = np.arange(24)
        >>> b= a.reshape(4,2,3)
        >>> c = b[1:3:1,1:2:3,[0,2,2,1]]
        >>> c.shape
        (2, 1, 4)
        >>> c[1,0,2]
        np.int64(17)
        >>> b[2,1,2]
        np.int64(17)
    \ingroup geometry
    \tparam Tshape 数据类型
    \tparam Tslices 坐标类型 example cs::cartesian
    \tparam Tselect 数据维度
    \tparam axis
    */
    template <typename Tshape, typename Tslices, typename Tselect, size_t axis>
    struct map_slice_select_2_base_selectT
    {
        // using unsigned_slices = std::conditional_t<is_lrangesT<Tslices>::type::value, signed_slice2real_sliceT<Tshape, Tslices>, common::identity_type<Tslices>>::type;
        // using slice_result_shape = slice_shapeT<Tshape, unsigned_slices>::type;
        // using unsigned_select = std::conditional_t<idx_seq::is_aselect_seq_v<Tselect>, shape_idx::normalize_selection<slice_result_shape, Tselect>, common::identity_type<Tselect>>::type;
        // using type = map_slice_select_2_base_selectT<Tshape, unsigned_slices, unsigned_select, axis>::type;
    };

    template <
        t_dimension _Tshape_head, t_dimension... _Tshape_tails,
        t_dimension _From, t_dimension _To, t_astep _Step, typename... _Tslice_tails,
        t_dimension _Tslect_head, t_dimension... _Tslect_tails, size_t axis>
    struct map_slice_select_2_base_selectT<
        shape_idx::shape<_Tshape_head, _Tshape_tails...>,
        type_list::typelist<sliceT<
                                std::integral_constant<t_dimension, _From>,
                                std::integral_constant<t_dimension, _To>,
                                std::integral_constant<t_astep, _Step>>,
                            _Tslice_tails...>,
        shape_idx::select<_Tslect_head, _Tslect_tails...>, axis>
    //_Tshape_head > _Tslect_head
    {
        // static constexpr t_dimension _Off = _Tslect_head * _Step + _From;
        using _nextshape = shape_idx::shape<_Tshape_tails...>;
        using _nextslice = type_list::typelist<_Tslice_tails...>;
        using _nextselect = shape_idx::select<_Tslect_tails...>;
        using _back = map_slice_select_2_base_selectT<_nextshape, _nextslice, _nextselect, axis - 1>::type;
        using type = shape_idx::push_front_t<_back, _Tslect_head * _Step + _From>;
    };

    template <
        t_dimension _Tshape_head,
        t_dimension _From, t_dimension _To, t_astep _Step,
        t_dimension _Tslect_head>
    struct map_slice_select_2_base_selectT<
        shape_idx::shape<_Tshape_head>,
        type_list::typelist<sliceT<
            std::integral_constant<t_dimension, _From>,
            std::integral_constant<t_dimension, _To>,
            std::integral_constant<t_astep, _Step>>>,
        shape_idx::select<_Tslect_head>, 0>
    //_Tshape_head > _Tslect_head
    {
        using type = shape_idx::select<_Tslect_head * _Step + _From>;
    };

    template <
        t_dimension _Tshape_head, t_dimension... _Tshape_tails,
        typename... _Tslice_tails,
        t_dimension _Tslect_head, t_dimension... _Tslect_tails, size_t axis>
    struct map_slice_select_2_base_selectT<
        shape_idx::shape<_Tshape_head, _Tshape_tails...>,
        type_list::typelist<slice_defaultT, _Tslice_tails...>,
        shape_idx::select<_Tslect_head, _Tslect_tails...>, axis>
    //_Tshape_head > _Tslect_head
    {
        using _nextshape = shape_idx::shape<_Tshape_tails...>;
        using _nextslice = type_list::typelist<_Tslice_tails...>;
        using _nextselect = shape_idx::select<_Tslect_tails...>;
        using _back = map_slice_select_2_base_selectT<_nextshape, _nextslice, _nextselect, axis - 1>::type;
        using type = shape_idx::push_front_t<_back, _Tslect_head>;
    };

    template <
        t_dimension _Tshape_head,
        t_dimension _Tslect_head>
    struct map_slice_select_2_base_selectT<
        shape_idx::shape<_Tshape_head>,
        type_list::typelist<slice_defaultT>,
        shape_idx::select<_Tslect_head>, 0>
    //_Tshape_head > _Tslect_head
    {
        using type = shape_idx::select<_Tslect_head>;
    };

    template <
        t_dimension _Tshape_head, t_dimension... _Tshape_tails,
        t_dimension... _Indices, typename... _Tslice_tails,
        t_dimension _Tslect_head, t_dimension... _Tslect_tails, size_t axis>
    struct map_slice_select_2_base_selectT<
        shape_idx::shape<_Tshape_head, _Tshape_tails...>,
        type_list::typelist<sliceT<
                                idx_seq::idx_sequence<t_dimension, _Indices...>,
                                void,
                                void>,
                            _Tslice_tails...>,
        shape_idx::select<_Tslect_head, _Tslect_tails...>, axis>
    //_Tshape_head > _Tslect_head
    {
        static constexpr t_dimension _Off = idx_seq::nth_t<idx_seq::idx_sequence<t_dimension, _Indices...>, _Tslect_head>::value;
        using _nextshape = shape_idx::shape<_Tshape_tails...>;
        using _nextslice = type_list::typelist<_Tslice_tails...>;
        using _nextselect = shape_idx::select<_Tslect_tails...>;
        using _back = map_slice_select_2_base_selectT<_nextshape, _nextslice, _nextselect, axis - 1>::type;
        using type = shape_idx::push_front_t<_back, _Off>;
    };

    template <
        t_dimension _Tshape_head,
        t_dimension... _Indices,
        t_dimension _Tslect_head>
    struct map_slice_select_2_base_selectT<
        shape_idx::shape<_Tshape_head>,
        type_list::typelist<sliceT<
            idx_seq::idx_sequence<t_dimension, _Indices...>,
            void,
            void>>,
        shape_idx::select<_Tslect_head>, 0>
    //_Tshape_head > _Tslect_head
    {
        using type = shape_idx::select<idx_seq::nth_t<idx_seq::idx_sequence<t_dimension, _Indices...>, _Tslect_head>::value>;
    };

    template <
        typename _Tshape,
        t_dimension _From, typename... _Tslice_tails,
        typename _Tselect, size_t axis>
    struct map_slice_select_2_base_selectT<
        _Tshape,
        type_list::typelist<sliceT<std::integral_constant<t_dimension, _From>, void, void>,
                            _Tslice_tails...>,
        _Tselect, axis>
    {
        using _nextshape = shape_idx::pop_front_t<_Tshape>;
        using _nextslice = type_list::typelist<_Tslice_tails...>;
        using _nextselect = _Tselect;
        using _back = map_slice_select_2_base_selectT<_nextshape, _nextslice, _nextselect, axis - 1>::type;
        using type = shape_idx::push_front_t<_back, _From>;
    };

    template <typename _Tshape, t_dimension _From, typename _Tselect>
    struct map_slice_select_2_base_selectT<
        _Tshape,
        type_list::typelist<sliceT<std::integral_constant<t_dimension, _From>, void, void>>,
        _Tselect, 0>
    {
        using type = shape_idx::select<_From>;
    };
} // namespace cpie::views::shape_slc::details