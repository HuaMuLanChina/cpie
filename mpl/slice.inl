#include "shape.hpp"
#include "type_list.hpp"

namespace cpie::mpl::views::shape_slc::details
{
    template <t_dimension _From, t_dimension _To, t_astep _Step>
    struct sliceT<std::integral_constant<t_dimension, _From>, std::integral_constant<t_dimension, _To>, std::integral_constant<t_astep, _Step>>
    {
        static constexpr bool is_contiguous = false;
        _NODISCARD static constexpr size_t size() noexcept
        {
            return _Step > 0 ? (_To - _From - 1) / _Step + 1 : (_From - _To - 1) / (-_Step) + 1;
        }
    };

    template <t_dimension _From, t_dimension _To>
    struct sliceT<std::integral_constant<t_dimension, _From>, std::integral_constant<t_dimension, _To>, std::integral_constant<t_astep, 1>>
    {
        static constexpr bool is_contiguous = true;
        _NODISCARD static constexpr size_t size() noexcept
        {
            return (_To - _From);
        }
    };

    template <t_dimension _From>
    struct sliceT<std::integral_constant<t_dimension, _From>, void, void>
    {
        static constexpr bool is_contiguous = true;
        _NODISCARD static constexpr size_t size() noexcept
        {
            return 1;
        }
    };

    template <t_dimension... _Indices>
    struct sliceT<idx_seq::idx_sequence<t_dimension, _Indices...>, void, void>
    {
        static constexpr bool is_contiguous = false; // to do : is_contigous_sequence ?
        _NODISCARD static constexpr size_t size() noexcept
        {
            return sizeof...(_Indices);
        }
    };

    template <typename _Tslice>
    struct is_default_sliceT : std::false_type
    {
    };

    template <>
    struct is_default_sliceT<slice_defaultT> : std::true_type
    {
    };

    template <typename _Tslice>
    struct is_signed_sliceT : std::false_type
    {
    };

    template <t_aselect _From, t_aselect _To, t_astep _Step>
    struct is_signed_sliceT<sliceT<std::integral_constant<t_aselect, _From>,
                                   std::integral_constant<t_aselect, _To>,
                                   std::integral_constant<t_astep, _Step>>> : std::true_type
    {
    };

    template <t_aselect _From>
    struct is_signed_sliceT<sliceT<std::integral_constant<t_aselect, _From>,
                                   void,
                                   void>> : std::true_type
    {
    };

    template <t_aselect... _Indices>
    struct is_signed_sliceT<sliceT<idx_seq::idx_sequence<t_aselect, _Indices...>,
                                   void,
                                   void>> : std::true_type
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
    struct idx_2_slicesT
    {
    };

    template <t_dimension IHead, t_dimension... ITails>
    struct idx_2_slicesT<IHead, ITails...>
    {
        using _slice = sliceT<
            std::integral_constant<t_dimension, IHead>,
            std::integral_constant<t_dimension, IHead + 1>,
            std::integral_constant<t_astep, 1>>;
        using type = type_list::push_front_t<typename idx_2_slicesT<ITails...>::type, _slice>;
    };

    template <t_dimension ILast>
    struct idx_2_slicesT<ILast>
    {
        using _slice = sliceT<
            std::integral_constant<t_dimension, ILast>,
            std::integral_constant<t_dimension, ILast + 1>,
            std::integral_constant<t_astep, 1>>;
        using type = type_list::typelist<_slice>;
    };

    template <t_aselect... Idx>
    struct Idx_2_slicesT;

    template <t_aselect IHead, t_aselect... ITails>
    struct Idx_2_slicesT<IHead, ITails...>
    {
        using _slice = sliceT<
            std::integral_constant<t_aselect, IHead>,
            std::integral_constant<t_aselect, IHead + 1>,
            std::integral_constant<t_astep, 1>>;
        using type = type_list::push_front_t<typename Idx_2_slicesT<ITails...>::type, _slice>;
    };

    template <t_aselect ILast>
    struct Idx_2_slicesT<ILast>
    {
        using _slice = sliceT<
            std::integral_constant<t_aselect, ILast>,
            std::integral_constant<t_aselect, ILast + 1>,
            std::integral_constant<t_astep, 1>>;
        using type = type_list::typelist<_slice>;
    };
    //-----------------------------------------------------

    template <typename Ishape>
    struct select_2_slicesT;

    template <t_dimension... Idx>
    struct select_2_slicesT<shape_idx::select<Idx...>>
    {
        using type = typename idx_2_slicesT<Idx...>::type;
    };

    template <typename Ishape>
    struct aselect_2_slicesT;

    template <t_aselect... Idx>
    struct aselect_2_slicesT<shape_idx::aselect<Idx...>>
    {
        using type = typename Idx_2_slicesT<Idx...>::type;
    };

    //-----------------------------------------------------
    template <typename Tshape, typename Tselect>
    struct slice_selectT
    {
        using _fronts = typename select_2_slicesT<Tselect>::type;
        using _backs = type_list::repeat_t<slice_defaultT, Tshape::size() - Tselect::size()>;
        using type = type_list::concatenate_t<_fronts, _backs>;
    };

    template <typename Tshape, typename Tselect>
    struct slice_aselectT
    {
        using _fronts = typename aselect_2_slicesT<Tselect>::type;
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

    template <typename Tshape, typename Taselect>
    struct slice_aselect_rT
    {
        using _fronts = type_list::repeat_t<slice_defaultT, Tshape::size() - Taselect::size()>;
        using _backs = typename aselect_2_slicesT<Taselect>::type;
        using type = type_list::concatenate_t<_fronts, _backs>;
    };
    //-----------------------------------------------------

    template <typename Tshape, t_dimension... Iselect>
    struct slice_idxT
    {
        using _fronts = typename idx_2_slicesT<Iselect...>::type;
        using _backs = type_list::repeat_t<slice_defaultT, Tshape::size() - sizeof...(Iselect)>;
        using type = type_list::concatenate_t<_fronts, _backs>;
    };

    template <typename Tshape, t_aselect... Iselect>
    struct slice_IdxT
    {
        using _fronts = typename Idx_2_slicesT<Iselect...>::type;
        using _backs = type_list::repeat_t<slice_defaultT, Tshape::size() - sizeof...(Iselect)>;
        using type = type_list::concatenate_t<_fronts, _backs>;
    };
    //-----------------------------------------------------

    template <typename Tshape, t_dimension... Iselect>
    struct slice_idx_rT
    {
        using _fronts = type_list::repeat_t<slice_defaultT, Tshape::size() - sizeof...(Iselect)>;
        using _backs = typename idx_2_slicesT<Iselect...>::type;
        using type = type_list::concatenate_t<_fronts, _backs>;
    };

    template <typename Tshape, t_aselect... Iaselect>
    struct slice_Idx_rT
    {
        using _fronts = type_list::repeat_t<slice_defaultT, Tshape::size() - sizeof...(Iaselect)>;
        using _backs = typename Idx_2_slicesT<Iaselect...>::type;
        using type = type_list::concatenate_t<_fronts, _backs>;
    };

    //-----------------------------------------------------
    template <typename Tshape, typename _Tslices>
    struct slice_shapeT
    {
    };

    template <typename Tshape, typename _Tslice_head, typename... _Tslice_tails>
    struct slice_shapeT<Tshape, type_list::typelist<_Tslice_head, _Tslice_tails...>>
    {
        using _recursive = typename slice_shapeT<idx_seq::pop_front_t<Tshape>, type_list::typelist<_Tslice_tails...>>::type;
        using type = shape_idx::push_front_t<_recursive, _Tslice_head::size()>;
    };

    /*!
    \brief specialize for sliceT<std::integral_constant<t_dimension, _From>, void, void>
    */
    template <typename Tshape, t_dimension _From, typename... _Tslice_tails>
    struct slice_shapeT<Tshape, type_list::typelist<sliceT<std::integral_constant<t_dimension, _From>, void, void>, _Tslice_tails...>>
    {
        using _type = typename slice_shapeT<idx_seq::pop_front_t<Tshape>, type_list::typelist<_Tslice_tails...>>::type;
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
    struct slice_shapeT<idx_seq::idx_sequence<t_dimension, _Tshape_head, _Tshape_tails...>, type_list::typelist<slice_defaultT, _Tslice_tails...>>
    {
        using _recursive = typename slice_shapeT<idx_seq::idx_sequence<t_dimension, _Tshape_tails...>, type_list::typelist<_Tslice_tails...>>::type;
        using type = shape_idx::push_front_t<_recursive, _Tshape_head>;
    };

    template <>
    struct slice_shapeT<idx_seq::idx_sequence<t_dimension>, type_list::typelist<>>
    {
        using type = idx_seq::idx_sequence<t_dimension>;
    };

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
    struct map_slice_select_2_base_selectT;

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
} // namespace cpie::mpl::views::shape_slc::details