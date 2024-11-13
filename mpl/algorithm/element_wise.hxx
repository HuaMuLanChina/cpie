#ifndef CPIE_MPL_ALGORITHM_ELEMENT_WISE_HXX
#define CPIE_MPL_ALGORITHM_ELEMENT_WISE_HXX

#include "mpl/virtual_primary_template.hpp"
#include "mpl/compute_order.hxx"
#include "mpl/concepts.hxx"

namespace cpie::mpl::alg
{
    template <compute_order order = compute_order::any, concepts::PieTensorLike T0, concepts::PieTensorLike T1, typename BinaryOp>
        requires(shape_idx::shape_equivalent_v<typename dimension<T0>::type, typename dimension<T1>::type>)
    inline constexpr void inplace_element_wise_op(T0 &p, const T1 &v, BinaryOp op);

    template <template <typename> class BinaryOp, compute_order order = compute_order::any, concepts::PieTensorLike T0, concepts::PieTensorLike T1>
        requires(shape_idx::shape_equivalent_v<typename dimension<T0>::type, typename dimension<T1>::type>)
    inline constexpr void inplace_element_wise_op(T0 &p, const T1 &v);

    template <compute_order order = compute_order::any, concepts::PieTensorLike T0, typename UnaryOp>
    inline constexpr void inplace_element_wise_op(T0 &p, UnaryOp uop);

    template <template <typename> class UnaryOp, compute_order order = compute_order::any, concepts::PieTensorLike T0>
    inline constexpr void inplace_element_wise_op(T0 &p);

    template <compute_order order = compute_order::any, concepts::PieTensorLike T0, concepts::PieTensorLike T1, concepts::PieMask Tmask, typename BinaryOp>
        requires(shape_idx::shape_equivalent_v<typename dimension<T0>::type, typename dimension<T1>::type> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<T0>, dimension_t<Tmask>>)
    inline constexpr void inplace_element_wise_mop(T0 &p, const T1 &v, const Tmask &mask, BinaryOp bop);

    template <template <typename> class BinaryOp, compute_order order = compute_order::any, concepts::PieTensorLike T0, concepts::PieTensorLike T1, concepts::PieMask Tmask>
        requires(shape_idx::shape_equivalent_v<typename dimension<T0>::type, typename dimension<T1>::type> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<T0>, dimension_t<Tmask>>)
    inline constexpr void inplace_element_wise_mop(T0 &p, const T1 &v, const Tmask &mask);

    template <compute_order order = compute_order::any, concepts::PieTensorLike T0, concepts::PieMask Tmask, typename UnaryOp>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T0>, dimension_t<Tmask>>)
    inline constexpr void inplace_element_wise_mop(T0 &p, const Tmask &mask, UnaryOp uop);

    template <template <typename> class UnaryOp, compute_order order = compute_order::any, concepts::PieTensorLike T0, concepts::PieMask Tmask>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T0>, dimension_t<Tmask>>)
    inline constexpr void inplace_element_wise_mop(T0 &p, const Tmask &mask);
} /*end cpie::mpl::alg*/

#endif