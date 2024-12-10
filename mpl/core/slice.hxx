#ifndef PIE_MPL_SLICE_HXX
#define PIE_MPL_SLICE_HXX

#include "shape.hpp"
#include "type_list.hpp"

namespace cpie::views::shape_slc
{
    namespace details
    {
        struct slice_defaultT;

        template <typename _From, typename _To = void, typename _Step = void>
        struct sliceT;

        template <typename _Tslice>
        struct is_default_sliceT;

        //-----------------------------------------
        template <typename _Tslice>
        struct is_signed_sliceT;

        template <typename _Tslice>
        struct is_unsigned_sliceT;
        //-----------------------------------------

        template <typename List>
        struct is_lrangesT;

        template <typename List>
        struct _is_lrangesT;

        //-----------------------------------------

        template <typename _Tsliceslist>
        struct is_bijectiveT;

        template <typename _Tsliceslist>
        struct is_contiguousT;

        //-----------------------------------------
        template <t_dimension... Idx>
        struct dimension_idx_2_slicesT;

        template <t_aselect... Idx>
        struct aselect_idx_2_slicesT;

        //-----------------------------------------
        template <typename TselectORaselect>
        struct select_2_lidxT;

        //-----------------------------------------
        template <typename Ishape>
        struct select_2_slicesT;

        //-----------------------------------------
        template <typename Tshape, typename Tselect>
        struct slice_selectT;

        //-----------------------------------------
        template <typename Tshape, typename Tselect>
        struct slice_select_rT;

        //-----------------------------------------

        template <typename Tshape, typename Fsel, typename Bsel>
        struct slice_select_mT;

        //-----------------------------------------
        template <typename Tshape, t_dimension... Iselect>
        struct _slice_idxT;

        template <typename Tshape, t_aselect... Iselect>
        struct slice_idxT;

        //-----------------------------------------
        template <typename Tshape, t_dimension... Iselect>
        struct _slice_idx_rT;

        template <typename Tshape, t_aselect... Iselect>
        struct slice_idx_rT;

        //-----------------------------------------

        template <typename Tshape, typename _Tslices>
        struct signed_slice2real_sliceT;

        template <typename Tshape, typename _Tslices, bool is_signed = is_lrangesT<_Tslices>::type::value>
        struct slice_shapeT;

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
        template <typename Tshape, typename Tslices, typename Tselect, size_t axis = Tshape::size() - 1>
        struct map_slice_select_2_base_selectT;
    } // namespace details

    template <typename _Tslice>
    using is_default_slice_t = details::is_default_sliceT<_Tslice>::type;

    template <typename _Tslice>
    constexpr bool is_default_slice_v = is_default_slice_t<_Tslice>::value;

    template <typename _Tslice>
    using is_signed_slice_t = details::is_signed_sliceT<_Tslice>::type;

    template <typename _Tslice>
    constexpr bool is_signed_slice_v = is_signed_slice_t<_Tslice>::value;

    template <typename List>
    using is_lranges_t = typename details::is_lrangesT<List>::type;

    template <typename List>
    constexpr bool is_lranges_v = is_lranges_t<List>::value;

    template <typename List>
    using _is_lranges_t = typename details::_is_lrangesT<List>::type;

    template <typename List>
    constexpr bool _is_lranges_v = _is_lranges_t<List>::value;

    template <typename _Tsliceslist>
    using is_bijective = typename details::is_bijectiveT<_Tsliceslist>::type;

    template <typename _Tsliceslist>
    using is_contiguous = typename details::is_contiguousT<_Tsliceslist>::type;

    /*!
    \brief slice result shape
    */
    template <typename Tshape, typename _Tslices>
    using slice_shape_t = typename details::slice_shapeT<Tshape, _Tslices>::type;

    template <typename Tshape, typename _Tslices>
    using signed2real_t = typename details::signed_slice2real_sliceT<Tshape, _Tslices>::type;

    /*!
    \brief 用Tslices对Tshape进行剪切后选取Tselect对应到没有剪切的Tshape中的选取类型
    \details slicing
    \tparam Tshape
    \tparam Tslices
    \tparam Tselect
    */
    template <typename Tbase_shape, typename Tslices, typename Tselect>
    using map_slice_i_2_base_i_t = typename details::map_slice_select_2_base_selectT<Tbase_shape, Tslices, Tselect>::type;

    /*!
    \brief array[From:To:Step,0:2] result shape (N,2) , N = (_To - _From - 1) / _Step + 1 when _Step>0 else (_From - _To - 1) / (-_Step) + 1
    \details slicing
    \tparam From >0
    \tparam To >0
    \tparam Step >0
    */
    template <t_aselect From, t_aselect To, t_astep Step>
    using lrange3 = details::sliceT<std::integral_constant<t_aselect, From>, std::integral_constant<t_aselect, To>, std::integral_constant<t_astep, Step>>;

    template <t_dimension From, t_dimension To, t_astep Step>
    using _lrange3 = details::sliceT<std::integral_constant<t_dimension, From>, std::integral_constant<t_dimension, To>, std::integral_constant<t_astep, Step>>;

    /*!
    \brief array[From:To:1,0:2] result shape (N,2) ,N = (_To - _From)
    \details slicing
    \tparam From
    \tparam To
    */
    template <t_aselect From, t_aselect To>
    using lrange2 = details::sliceT<std::integral_constant<t_aselect, From>, std::integral_constant<t_aselect, To>, std::integral_constant<t_astep, 1>>;

    template <t_dimension From, t_dimension To>
    using _lrange2 = details::sliceT<std::integral_constant<t_dimension, From>, std::integral_constant<t_dimension, To>, std::integral_constant<t_astep, 1>>;

    /*!
    \brief array[From,0:2] result shape (2)
    \details slicing
    \tparam From
    */
    template <t_aselect From>
    using lidx1 = details::sliceT<std::integral_constant<t_aselect, From>, void, void>;

    template <t_dimension From>
    using _lidx1 = details::sliceT<std::integral_constant<t_dimension, From>, void, void>;

    /*!
    \brief array[From:From+1:1,0:2] result shape (1,2)
    \details no slicing
    \tparam From
    */
    template <t_aselect From>
    using lrange1 = details::sliceT<std::integral_constant<t_aselect, From>, std::integral_constant<t_aselect, From + 1>, std::integral_constant<t_astep, 1>>;

    template <t_dimension From>
    using _lrange1 = details::sliceT<std::integral_constant<t_dimension, From>, std::integral_constant<t_dimension, From + 1>, std::integral_constant<t_astep, 1>>;

    /*!
    \brief array[:,0:2] result shape (N,2) N=array.shape()[0]
    \details no slicing
    \tparam From
    */
    using lrange0 = details::slice_defaultT;
    using _lrange0 = details::slice_defaultT;

    /*!
    \brief array[[idx0,idx1,idx2],0:2] result shape (3,2);
    \details slicing
    \tparam From
    \tparam To
    \tparam Step
    */
    template <t_aselect... idx>
    using lrangeN = details::sliceT<idx_seq::idx_sequence<t_aselect, idx...>, void, void>;

    template <t_dimension... idx>
    using _lrangeN = details::sliceT<idx_seq::idx_sequence<t_dimension, idx...>, void, void>;

    //-----------------------------------------//-----------------------------------------
    template <typename... slices>
    using lranges = type_list::typelist<slices...>;

    template <typename... slices>
    using _lranges = type_list::typelist<slices...>;

    //-----------------------------------------//-----------------------------------------
    // template <t_dimension... Idx>
    // using _lranges_of_range1_from_idx = typename details::dimension_idx_2_slicesT<Idx...>::type;

    // template <t_aselect... Idx>
    // using lranges_of_range1_from_idx = typename details::aselect_idx_2_slicesT<Idx...>::type;

    // //-----------------------------------------//-----------------------------------------
    // template <concepts::PieDimensionSeq Tselect>
    // using _lranges_of_range1_from_select = typename details::select_2_slicesT<Tselect>::type;

    // template <concepts::PieAselectSeq Taselect>
    // using lranges_of_range1_from_select = typename details::select_2_slicesT<Taselect>::type;
    //-----------------------------------------//-----------------------------------------

    /*!
    \brief shape<x,y,z> I:X,Y lranges<lrange1<X>, lrange1<Y>, lrange0>
    \details slicing from inidces
    \tparam Tshape
    \tparam I
    */
    template <typename Tshape, t_dimension... I>
    using _lranges_from_idx = typename details::_slice_idxT<Tshape, I...>::type;

    template <typename Tshape, t_aselect... I>
    using lranges_from_idx = typename details::slice_idxT<Tshape, I...>::type;

    //-----------------------------------------//-----------------------------------------
    template <typename Tshape, typename TselectORaselect>
    using lranges_from_select = typename details::slice_selectT<Tshape, TselectORaselect>::type;

    //-----------------------------------------//-----------------------------------------

    /*!
    \brief shape<x,y,z> I:Y,Z lranges<lrange0,lrange1<Y>, lrange1<Z>>
    \details slicing from inidces
    \tparam Tshape
    \tparam I
    */
    template <typename Tshape, t_dimension... I>
    using _lranges_from_idx_r = typename details::_slice_idx_rT<Tshape, I...>::type;

    template <typename Tshape, t_aselect... I>
    using lranges_from_idx_r = typename details::slice_idx_rT<Tshape, I...>::type;

    //-----------------------------------------//-----------------------------------------
    template <typename Tshape, concepts::PieDimensionSeq Tselect>
    using _lranges_from_select_r = typename details::slice_select_rT<Tshape, Tselect>::type;

    template <typename Tshape, concepts::PieAselectSeq Taselect>
    using lranges_from_select_r = typename details::slice_select_rT<Tshape, Taselect>::type;

    //-----------------------------------------//-----------------------------------------

    template <typename Tshape, typename Fsel, typename Bsel>
    using lranges_from_select_m = details::slice_select_mT<Tshape, Fsel, Bsel>::type;
    // namespace traits
    // {
    //     template <typename _From, typename _To, typename _Step>
    //     struct type_name<views::shape_slc::details::sliceT<_From, _To, _Step>>;

    //     template <typename... slices>
    //     struct type_name<views::shape_slc::lranges<slices...>>
    //     {
    //         inline constexpr static const std::string name()
    //         {
    //             const std::string a = ((type_name<slices>::name() + ",") + ...);
    //             const std::string c = "lranges" + a;
    //             return "c" + c;
    //         }
    //     };
    // } // namespace traits

} // namespace cpie::views::shape_slc

namespace cpie::concepts
{
    template <typename T>
    concept _PieLrange = views::shape_slc::_is_lranges_v<T>;

    template <typename T>
    concept PieLrange = views::shape_slc::is_lranges_v<T>;
} // namespace cpie::concepts

#endif