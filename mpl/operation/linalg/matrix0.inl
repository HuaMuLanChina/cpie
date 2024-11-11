
#include "mpl/utls/for_range_i.hpp"
#include "mpl/tensor/vec.hpp"
#include "mpl/tensor/matrix.hpp"
#include "mpl/alg.hpp"
#include "mpl/functional.hpp"

namespace cpie::mpl::linalg
{
    namespace details
    {
        //TO DO use accumulate...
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
                result_type result{};
                utls::for_range_i<shape_idx::front_t<dim_l>::value>(
                    [&](auto i)
                    {
                        utls::for_range_i<shape_idx::back_t<dim_l>::value>(
                            [&](auto j)
                            {
                                set<i>(result, (get<i>(result) + get<i, j>(l) * get<j>(r)));
                            });
                    });
                return result_type{result};
            }

            template <concepts::PieMatrix _TmatMxN, concepts::PieMatrix _TmatNxK>
            inline static constexpr result_type result(const _TmatMxN &l, const _TmatNxK &r)
            {
                result_type result{};
                utls::for_range_i<shape_idx::back_t<dim_l>::value>(
                    [&](auto n)
                    {
                        utls::for_range_i<shape_idx::front_t<dim_l>::value>(
                            [&](auto i)
                            {
                                utls::for_range_i<shape_idx::back_t<dim_r>::value>(
                                    [&](auto j)
                                    {
                                        auto a = n;
                                        set<i, j>(result, (get<i, j>(result) + get<i, a>(l) * get<a, j>(r)));
                                    });
                            });
                    });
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