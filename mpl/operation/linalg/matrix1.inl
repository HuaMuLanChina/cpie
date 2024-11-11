
#include "mpl/utls/for_range_i.hpp"
#include "mpl/tensor/vec.hpp"
#include "mpl/tensor/matrix.hpp"
#include "mpl/alg.hpp"
#include "mpl/functional.hpp"
#include "mpl/operation/math/arithm.hpp"
#include "mpl/operation/math/sum.hpp"

namespace cpie::mpl::linalg
{
    namespace details
    {
        // TO DO use accumulate...
        template <typename _Tl, typename _Tr>
        struct _matrix_multiply
        {
            using dim_l = dimension_t<_Tl>;
            using dim_r = dimension_t<_Tr>;
            using result_shape = shape_idx::result_shape_of_matrix_multiply<dim_l, dim_r>;
            using compute_type = std::common_type_t<value_type_t<_Tl>, value_type_t<_Tr>>;
            using result_type = tensor<compute_type, result_shape>;

            template <concepts::PieMatrix _TmatMxN, concepts::PieVec _TvecN>
            inline static constexpr result_type result(const _TmatMxN &l, const _TvecN &r)
            {
                auto x = x_multiply(l, r);
                result_type result = math::sum<1>(x);
                return result_type{result};
            }

            template <concepts::PieMatrix _TmatMxN, concepts::PieMatrix _TmatNxK>
            inline static constexpr result_type result(const _TmatMxN &l, const _TmatNxK &r)
            {
                using lTshape = shape_idx::reverse_t<dim_l>;
                using rshape = dimension_t<_TmatNxK>;
                auto NxM = x_MT(l);
                auto NxMx1 = x_reshape<shape_idx::push_back_t<lTshape, 1>>(NxM);
                auto Nx1xK = x_reshape<shape_idx::front_t<rshape>::value, 1, shape_idx::back_t<rshape>::value>(r);
                auto x = x_multiply(NxMx1, Nx1xK);
                result_type result = math::sum<0>(x);
                return result_type{result};
            }
        };
    } // namespace details

    /*!
    \brief 矩阵乘法
    \details matrix@matrix like(A,B)@(B,C) = (A,C)   matrix@vec (A,B)@(B) = (A)
    \ingroup matrix
    \tparam _Tl
    \tparam _Tr
    */
    template <typename _Tl, typename _Tr>
        requires shape_idx::is_shape_can_do_matrix_mult_v<dimension_t<_Tl>, dimension_t<_Tr>>
    inline constexpr auto matrix_multiply(const _Tl &l, const _Tr &r)
    {
        return details::_matrix_multiply<_Tl, _Tr>::result(l, r);
    }

} // namespace cpie