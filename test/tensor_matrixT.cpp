#include <iostream>
#include <cassert>
#include <numbers>

#include "tensor_matrixT.hpp"
#include "mpl/op_math.hpp"
#include "mpl/tensor.hpp"
#include "mpl/operation/linalg/matrix.hpp"
#include "mpl/operation/logic/allclose.hpp"
#include "mpl/utls/for_range_i.hpp"

using namespace cpie;

namespace matrixT_test_data
{
    static const float range[12] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
    static const float result3x3[3][3] = {42, 48, 54, 114, 136, 158, 186, 224, 262};
    static const float result2x2x2[2][2][2] = {10, 13, 28, 40, 172, 193, 244, 274};
    static const float vec4f_data[4] = {1, 3, 4, 1};
    static const float result_vec[3] = {14, 50, 86};
    using m223 = cpie::tensor<float, shape_idx::shape<2, 2, 3>>;
    using m232 = cpie::tensor<float, shape_idx::shape<2, 3, 2>>;
    using m34 = cpie::matrix<float, 3, 4>;
    using m43 = cpie::matrix<float, 4, 3>;
    using m33 = cpie::matrix<float, 3, 3>;
    using m44 = cpie::matrix<float, 4, 4>;
    using v2 = cpie::vec2<float>;
    static_assert(!is_expression_v<m34>);
    static_assert(!is_view_v<m34>);
} // namespace matrixT_test_data

static void test_static()
{
    using namespace matrixT_test_data;
    using namespace shape_idx;

    static_assert(concepts::PieMatrix4x4<m44>);
    static_assert(concepts::PieMatrix3x3<m33>);
    static_assert(concepts::PieVec2<v2>);

    static_assert(concepts::PieVec3<cpie::vec3d>);
    static_assert(concepts::PieVec2<cpie::vec2d>);
    static_assert(concepts::PieVec4<cpie::vec4d>);

    static_assert(is_shape_can_do_matrix_mult_v<shape<6>, shape<6>>);
    static_assert(is_shape_can_do_matrix_mult_v<shape<6>, shape<6, 5>>);
    static_assert(is_shape_can_do_matrix_mult_v<shape<5, 6>, shape<6, 5>>);
    static_assert(is_shape_can_do_matrix_mult_v<shape<4, 5, 6>, shape<6, 6, 5>>);
    static_assert(is_shape_can_do_matrix_mult_v<shape<5, 6>, shape<6>>);
    static_assert(is_shape_can_do_matrix_mult_v<shape<3, 3, 4>, shape<4, 3>>);
    static_assert(is_shape_can_do_matrix_mult_v<shape<4, 5, 6>, shape<6, 5>>);
    static_assert(!is_shape_can_do_matrix_mult_v<shape<5, 7>, shape<6, 5>>);
    static_assert(is_matrix_v<shape<3, 4>>);
    static_assert(is_matrix_v<shape<5, 4>>);
    static_assert(!is_matrix_v<shape<5, 4, 5>>);
    static_assert(equal_v<result_shape_of_matrix_multiply<shape<4>, shape<4>>, shape<1>>);
    static_assert(equal_v<result_shape_of_matrix_multiply<shape<4>, shape<4, 3>>, shape<3>>);
    static_assert(equal_v<result_shape_of_matrix_multiply<shape<3, 4>, shape<4, 3>>, shape<3, 3>>);
    static_assert(equal_v<result_shape_of_matrix_multiply<shape<3, 3, 4>, shape<4, 3>>, shape<3, 3, 3>>);
    static_assert(equal_v<result_shape_of_matrix_multiply<shape<3, 4>, shape<4>>, shape<3>>);
    static_assert(equal_v<result_shape_of_matrix_multiply<shape<5, 6, 3, 4>, shape<4>>, shape<5, 6, 3>>);
    static_assert(equal_v<result_shape_of_matrix_multiply<shape<4, 4, 4, 4>, shape<4>>, shape<4, 4, 4>>);

    static_assert(!concepts::PieMatrix4x4<float>);
    static_assert(!concepts::PieMatrix3x3<float>);
    static_assert(!concepts::PieVec2<float>);
    static_assert(concepts::PieMatrix3x3<int[3][3]>);
    static_assert(concepts::PieMatrix3x3<float[3][3]>);

    static_assert(concepts::PieMatrix4x4<int[4][4]>);
    static_assert(concepts::PieMatrix4x4<float[4][4]>);

    static_assert(concepts::PieVec<decltype(range)>);
    static_assert(concepts::PieVec4<decltype(vec4f_data)>);
    static_assert(concepts::PieVec3<decltype(result_vec)>);
    static_assert(concepts::PieVec2<float[2]>);
}

void test_tensor_matrix()
{
    using namespace matrixT_test_data;
    using namespace views::shape_slc;

    m34 a(range);
    m43 b(range);

    auto m334 = x_Reshape<-1, 3, 4>(x_tile<3, 1>(a));

    m223 m(range);
    m232 n(range);
    // matrix matrix_multiply (3,4)@(4,3)=(3,3)
    {
        auto c = linalg::matmul(a, b);
        assert(logic::allclose(c, result3x3));
    }

    {
        auto x = linalg::matmul(m334, b);
        auto r = x_Reshape<-1, 3, 3>(x_tile<3,1>(result3x3));
        assert(logic::allclose(x, r));
    }

    {
        auto c = x_matmul(a, b);
        assert(logic::allclose(c, result3x3));
    }
    // matrix matrix_multiply (3,4)@(4)=(3)
    {
        vec4f t0(vec4f_data);
        auto d = linalg::matmul(a, t0);
        assert(logic::allclose(d, result_vec));
    }

    {
        auto c = linalg::matmul(m, n);
        assert(logic::allclose(c, result2x2x2));
    }
}