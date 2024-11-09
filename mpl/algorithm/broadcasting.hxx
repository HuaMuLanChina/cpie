#ifndef CPIE_MPL_ALGRITHM_BROADCASTING_HXX
#define CPIE_MPL_ALGRITHM_BROADCASTING_HXX

#include "mpl/virtual_primary_template.hpp"

namespace cpie::mpl::alg
{
    /*!
        \brief inplace broadcasting
        \ingroup tensor
        \tparam BinaryOp binary function object
        \tparam T0
        \tparam T1
        \param p
        \param v
    */
    template <concepts::PieTensorLike T0, concepts::PieTensorLike T1, typename BinaryOp>
        requires(shape_idx::is_covered_v<dimension_t<T0>, dimension_t<T1>> && shape_idx::is_shape_broadcasting_v<dimension_t<T0>, dimension_t<T1>>)
    inline constexpr void inplace_shape_broadcasting_op(T0 &p, const T1 &v, BinaryOp bop);

    /*!
        \brief inplace broadcasting
        \ingroup tensor
        \tparam BinaryOp binary operation template with operator()(const T &lhs,const T &rhs); using T = std::common_type_t<T0,T1>
        \tparam T0
        \tparam T1
        \param p
        \param v
    */
    template <template <typename> class BinaryOp, concepts::PieTensorLike T0, concepts::PieTensorLike T1>
        requires(shape_idx::is_covered_v<dimension_t<T0>, dimension_t<T1>> && shape_idx::is_shape_broadcasting_v<dimension_t<T0>, dimension_t<T1>>)
    inline constexpr void inplace_shape_broadcasting_op(T0 &p, const T1 &v);

    
    /*!
        \brief inplace broadcasting with mask
        \ingroup tensor
        \tparam T0
        \tparam T1
        \param p
        \param v
        \tparam BinaryOp binary function object
        \param mask
    */
    template <concepts::PieTensorLike T0, concepts::PieTensorLike T1, concepts::PieMask Tmask, typename BinaryOp>
        requires(shape_idx::is_covered_v<dimension_t<T0>, dimension_t<T1>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<T0>, dimension_t<T1>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<T0>, dimension_t<Tmask>>)
    inline constexpr void inplace_shape_broadcasting_mop(T0 &p, const T1 &v, const Tmask &mask, BinaryOp bop);

    /*!
        \brief inplace broadcasting with mask
        \ingroup tensor
        \tparam BinaryOp binary operation template with operator()(const T &lhs,const T &rhs); using T = std::common_type_t<T0,T1>
        \tparam T0
        \tparam T1
        \param p
        \param v
    */
    template <template <typename> class BinaryOp, concepts::PieTensorLike T0, concepts::PieTensorLike T1, concepts::PieMask Tmask>
        requires(shape_idx::is_covered_v<dimension_t<T0>, dimension_t<T1>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<T0>, dimension_t<T1>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<T0>, dimension_t<Tmask>>)
    inline constexpr void inplace_shape_broadcasting_mop(T0 &p, const T1 &v, const Tmask &mask);
    
} // namespace cpie::mpl::alg

#endif