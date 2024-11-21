
#include <type_traits>
#include "mpl/core/shape.hpp"
#include "mpl/functional.hpp"
#include "mpl/utls/for_range_i.hpp"

/*爱因斯坦求积参考下*/
namespace cpie::mpl::alg
{
    template <compute_order order, concepts::PieTensorLike T0, concepts::PieTensorLike T1, typename BinaryOp>
        requires(shape_idx::shape_equivalent_v<typename dimension<T0>::type, typename dimension<T1>::type>)
    inline constexpr void inplace_element_wise_op(T0 &p, const T1 &v, BinaryOp op)
    {
        utls::for_range_ib_inplace<shape_idx::prod_v<dimension_t<T0>>, order>(p, v, true, op);
    };

    template <template <typename> class BinaryOp, compute_order order, concepts::PieTensorLike T0, concepts::PieTensorLike T1>
        requires(shape_idx::shape_equivalent_v<typename dimension<T0>::type, typename dimension<T1>::type>)
    inline constexpr void inplace_element_wise_op(T0 &p, const T1 &v)
    {
        using compute_type = std::common_type_t<value_type_t<T0>, value_type_t<T1>>;
        using op = BinaryOp<compute_type>;
        inplace_element_wise_op<order>(p, v, op{});
    }

    template <compute_order order, concepts::PieTensorLike T0, typename UnaryOp>
    inline constexpr void inplace_element_wise_op(T0 &p, UnaryOp uop)
    {
        utls::for_range_iu_inplace<shape_idx::prod_v<dimension_t<T0>>, order>(p, true, uop);
    }

    template <template <typename> class UnaryOp, compute_order order, concepts::PieTensorLike T0>
    inline constexpr void inplace_element_wise_op(T0 &p)
    {
        using d0 = dimension<T0>::type;
        using compute_type = value_type_t<T0>;
        using op = UnaryOp<compute_type>;
        inplace_element_wise_op<order>(p, op{});
    }

    template <compute_order order, concepts::PieTensorLike T0, concepts::PieTensorLike T1, concepts::PieMask Tmask, typename BinaryOp>
        requires(shape_idx::shape_equivalent_v<typename dimension<T0>::type, typename dimension<T1>::type> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<T0>, dimension_t<Tmask>>)
    inline constexpr void inplace_element_wise_mop(T0 &p, const T1 &v, const Tmask &mask, BinaryOp bop)
    {
        utls::for_range_ib_inplace<shape_idx::prod_v<dimension_t<T0>>, order>(p, v, mask, bop);
    }

    template <template <typename> class BinaryOp, compute_order order, concepts::PieTensorLike T0, concepts::PieTensorLike T1, concepts::PieMask Tmask>
        requires(shape_idx::shape_equivalent_v<typename dimension<T0>::type, typename dimension<T1>::type> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<T0>, dimension_t<Tmask>>)
    inline constexpr void inplace_element_wise_mop(T0 &p, const T1 &v, const Tmask &mask)
    {
        // 现在访问内部元素用的是shape展开flatten之后的线性索引，索引没有轴数必须和tensor的shape的axis相等的约束所以现在可以这样实现
        using d0 = shape_idx::decay_t<typename dimension<T0>::type>;
        using d1 = shape_idx::decay_t<typename dimension<T1>::type>;
        using compute_type = std::common_type_t<value_type_t<T0>, value_type_t<T1>>;
        using op = BinaryOp<compute_type>;
        inplace_element_wise_mop<order>(p, v, mask, op{});
    }

    template <compute_order order, concepts::PieTensorLike T0, concepts::PieMask Tmask, typename UnaryOp>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T0>, dimension_t<Tmask>>)
    inline constexpr void inplace_element_wise_mop(T0 &p, const Tmask &mask, UnaryOp uop)
    {
        utls::for_range_iu_inplace<shape_idx::prod_v<dimension_t<T0>>, order>(p, mask, uop);
    }

    template <template <typename> class UnaryOp, compute_order order, concepts::PieTensorLike T0, concepts::PieMask Tmask>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T0>, dimension_t<Tmask>>)
    inline constexpr void inplace_element_wise_mop(T0 &p, const Tmask &mask)
    {
        using d0 = dimension<T0>::type;
        using compute_type = value_type_t<T0>;
        using op = UnaryOp<compute_type>;
        utls::for_range_iu_inplace<shape_idx::prod_v<dimension_t<T0>>, order>(p, mask, op{});
    }
} /*end cpie::mpl::alg*/