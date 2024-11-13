#include <iostream>
#include <cassert>
#include <numbers>

#include "tensor_matrixT.hpp"
#include "mpl/op_math.hpp"
#include "mpl/tensor.hpp"
#include "mpl/operation/linalg/matrix.hpp"
#include "mpl/operation/cgraphic/matrix.hpp"
#include "mpl/utls/for_range_i.hpp"

using namespace cpie::mpl;

namespace matrixT_test_data
{
    static const float range[12] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
    static const float result3x3[12] = {42, 48, 54, 114, 136, 158, 186, 224, 262};
    static const float result2x2x2[8] = {10, 13, 28, 40, 172, 193, 244, 274};
    static const float vec4f_data[4] = {1, 3, 4, 1};
    static const float result_vec[3] = {14, 50, 86};
    static const float translate_vec[3] = {1, 0, 1};
    static const float translate[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 1, 0, 1, 1};
    static const float rotX45[9] = {1, 0, 0, 0, 0.707107, -0.707107, 0, 0.707107, 0.707107};
    using m223 = cpie::mpl::tensor<float, shape_idx::shape<2, 2, 3>>;
    using m232 = cpie::mpl::tensor<float, shape_idx::shape<2, 3, 2>>;
    using m34 = cpie::mpl::matrix<float, 3, 4>;
    using m43 = cpie::mpl::matrix<float, 4, 3>;
    using m33 = cpie::mpl::matrix<float, 3, 3>;
    using m44 = cpie::mpl::matrix<float, 4, 4>;
    using v2 = cpie::mpl::vec2<float>;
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

    static_assert(concepts::PieVec3<cpie::mpl::vec3d>);
    static_assert(concepts::PieVec2<cpie::mpl::vec2d>);
    static_assert(concepts::PieVec4<cpie::mpl::vec4d>);

    static_assert(is_shape_can_do_matrix_mult_v<shape<6>, shape<6>>);
    static_assert(is_shape_can_do_matrix_mult_v<shape<6>, shape<6, 5>>);
    static_assert(is_shape_can_do_matrix_mult_v<shape<5, 6>, shape<6, 5>>);
    static_assert(is_shape_can_do_matrix_mult_v<shape<4, 5, 6>, shape<6, 6, 5>>);
    static_assert(is_shape_can_do_matrix_mult_v<shape<5, 6>, shape<6>>);
    static_assert(is_shape_can_do_matrix_mult_v<shape<4, 5, 6>, shape<6, 5>>);
    static_assert(!is_shape_can_do_matrix_mult_v<shape<5, 7>, shape<6, 5>>);
    static_assert(is_matrix_v<shape<3, 4>>);
    static_assert(is_matrix_v<shape<5, 4>>);
    static_assert(!is_matrix_v<shape<5, 4, 5>>);
    static_assert(equal_v<result_shape_of_matrix_multiply<shape<4>, shape<4>>, shape<1>>);
    static_assert(equal_v<result_shape_of_matrix_multiply<shape<4>, shape<4, 3>>, shape<3>>);
    static_assert(equal_v<result_shape_of_matrix_multiply<shape<3, 4>, shape<4, 3>>, shape<3, 3>>);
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

    m223 m(range);
    m232 n(range);
    // matrix matrix_multiply (3,4)@(4,3)=(3,3)
    {
        auto c = linalg::matrix_multiply(a, b);
        utls::for_range_i<9>(
            [&](auto i)
            {
                assert(c.get<i>() == result3x3[i]);
            });
    }
    // matrix matrix_multiply (3,4)@(3)=(3)
    {
        vec4f t0(vec4f_data);
        auto d = linalg::matrix_multiply(a, t0);
        utls::for_range_i<3>(
            [&](auto i)
            {
                assert(d.get<i>() == result_vec[i]);
                // std::cout<< d.get<i>()<<"+";
            });
        // std::cout << std::endl;
    }

    {
        auto c = linalg::matrix_multiply(m, n);
        utls::for_range_i<8>(
            [&](auto i)
            {
                assert(c.get<i>() == result2x2x2[i]);
                // std::cout<< d.get<i>()<<"+";
            });
    }

    // matrix translate
    {
        auto id44 = views::to_tensor(x_identity<float, 4, 4>());
        using T = decltype(id44);
        {
            vec3f to(translate_vec);
            auto trans = cgraphic::translate(id44, to);
            utls::for_range_i<4 * 4>(
                [&](auto i)
                {
                    assert(trans.get<i>() == translate[i]);
                });
        }

        {
            vec4f to0({translate_vec[0], translate_vec[1], translate_vec[2], 1});
            auto trans0 = cgraphic::translate(id44, to0);
            utls::for_range_i<4 * 4>(
                [&](auto i)
                {
                    assert(trans0.get<i>() == translate[i]);
                });
        }

        {
            vec3f to0({1, 0, 0});
            auto rotate0 = cgraphic::rotation_from_axis(to0, float((45.0f / 180) * std::numbers::pi));
            utls::for_range_i<3 * 3>(
                [&](auto i)
                {
                    // assert(rotate0.get<i>() == rotX45[i]);
                    if ((i + 1) % 3 == 0)
                        std::cout << rotate0.get<i>() << "," << std::endl;
                    else
                        std::cout << rotate0.get<i>() << ",";
                });
            std::cout << std::endl;
        }
    }
}