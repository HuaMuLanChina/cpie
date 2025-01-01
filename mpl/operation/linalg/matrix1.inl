
#include "mpl/virtual_primary_template.hpp"
#include "mpl/tensor/matrix.hpp"
#include "mpl/utls/for_range_i.hpp"
#include "mpl/tensor/vec.hpp"
#include "mpl/tensor/matrix.hpp"
#include "mpl/alg.hpp"
#include "mpl/functional.hpp"
#include "mpl/operation/math/arithm.hpp"
#include "mpl/operation/math/sum.hpp"

namespace cpie::linalg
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
            using result_type = make_tensor_like_t<compute_type, result_shape>;

            template <concepts::PieVec _TvecMl, concepts::PieVec _TvecMr>
            inline static constexpr result_type result(const _TvecMl &l, const _TvecMr &r)
            {
                // auto x = x_multiply(l, r);
                // result_type result = math::sum<0>(x);
                // return result_type{result};
                PIE_MPL_NOT_IMPLIMENTED(_TvecMl) // use dot instead;
            }

            template <concepts::PieVec _TvecM, concepts::PieMatrix _TmatMxN>
            inline static constexpr result_type result(const _TvecM &l, const _TmatMxN &r)
            {
                auto Mx1 = x_reshape<shape_idx::push_back_t<dim_l, 1>>;
                auto x = x_multiply(Mx1, r);
                result_type result = math::sum<1>(x);
                return result_type{result};
            }

            template <concepts::PieMatrix _TmatMxN, concepts::PieVec _TvecN>
            inline static constexpr result_type result(const _TmatMxN &l, const _TvecN &r)
            {
                auto x = x_multiply(l, r);
                result_type result = math::sum<1>(x);
                return result_type{result};
            }

            template <typename _TmatXMxN, typename _TmatXNxK>
            inline static constexpr result_type result(const _TmatXMxN &l, const _TmatXNxK &r)
            {
                using lTshape = shape_idx::transpose_t<dim_l, true>;
                using xN1Kshape = shape_idx::insert_nth_t<dim_r, shape_idx::axis_v<dim_r, -1>, 1>;
                auto NxM = x_MT(l);
                auto NxMx1 = x_reshape<shape_idx::push_back_t<lTshape, 1>>(NxM);
                auto Nx1xK = x_reshape<xN1Kshape>(r);
                auto x = x_multiply(NxMx1, Nx1xK);

                result_type result = math::sum<-3>(x);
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
    inline constexpr auto matmul(const _Tl &l, const _Tr &r)
    {
        return details::_matrix_multiply<_Tl, _Tr>::result(l, r);
    }
} // namespace cpie::linalg

namespace cpie
{
    constexpr concepts::PieExp auto x_matmul(concepts::PieMatrixRef auto &&lhs, concepts::PieMatrixRef auto &&rhs)
    {
        using dim_l = dimension_t<decltype(lhs)>;
        using dim_r = dimension_t<decltype(rhs)>;

        using lTshape = shape_idx::transpose_t<dim_l, true>;
        using xN1Kshape = shape_idx::insert_nth_t<dim_r, shape_idx::axis_v<dim_r, -1>, 1>;
        auto NxM = x_MT(lhs);
        auto NxMx1 = x_reshape<shape_idx::push_back_t<lTshape, 1>>(NxM);
        auto Nx1xK = x_reshape<xN1Kshape>(rhs);
        auto x = x_multiply(NxMx1, Nx1xK);

        return x_Acc<-3, std::plus>(x);
    }
} // namespace cpie
