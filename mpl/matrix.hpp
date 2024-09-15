#ifndef CPIE_MLP_MATRIX_HPP
#define CPIE_MLP_MATRIX_HPP

#include "virtual_primary_template.hpp"
#include "tensor.hpp"

namespace cpie
{
    namespace mpl
    {
        template <typename Coords_Type, t_dimension D0, t_dimension D1, mem_order Order = mem_order::col_major>
        using matrix = tensor<Coords_Type, shape_idx::shape<D0, D1>, cs::cartesian, Order>;

        template <typename Coords_Type, mem_order Order = mem_order::col_major>
        using mat4x4 = matrix<Coords_Type, 4, 4, Order>;

        template <typename Coords_Type, mem_order Order = mem_order::col_major>
        using mat3x3 = matrix<Coords_Type, 3, 3, Order>;

        namespace shape_idx
        {
            namespace details
            {
                template <typename T>
                struct is_matrixT;

                template <typename _Tsl, typename _Tsr>
                struct is_shape_can_do_matrix_multT;

                template <typename _Tsl, typename _Tsr>
                struct result_shape_of_matrix_multiplyT;
            } // namespace details

            template <typename _Tsl, typename _Tsr>
            using result_shape_of_matrix_multiply = details::result_shape_of_matrix_multiplyT<_Tsl, _Tsr>::type;

            template <typename _Tshape>
            inline constexpr bool is_matrix_v = details::is_matrixT<_Tshape>::value;

            template <typename _T0, typename _T1>
            inline constexpr bool is_shape_can_do_matrix_mult_v = details::is_shape_can_do_matrix_multT<_T0, _T1>::value;

        } // namespace shape_idx

        namespace concepts
        {
            template <typename T>
            concept PieMatrix = shape_idx::is_matrix_v<dimension_t<T>>;

            template <typename T>
            concept PieMatrix4x4 = std::is_same_v<dimension_t<T>, shape_idx::shape<4, 4>>;

            template <typename T>
            concept PieMatrix3x3 = std::is_same_v<dimension_t<T>, shape_idx::shape<3, 3>>;
        }

    } // namespace mpl
} // namespace cpie

#include "matrix.inl"

#endif