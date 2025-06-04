#include "op_graphic_matrixT.hpp"

#include <iostream>
#include <cassert>

#include "mpl/tensor.hpp"
#include "mpl/operation/graphic/matrix.hpp"
#include "mpl/operation/logic/allclose.hpp"

using namespace cpie;

namespace op_graphic_matrix_test_data
{
    static const float translate_vec[3] = {1, 0, 1};
    static const float translate[4][4] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 1, 0, 1, 1};
    static const float rotX45[3][3] = {1, 0, 0, 0, 0.707107, -0.707107, 0, 0.707107, 0.707107};
}

void test_op_graphic_matrix()
{
    using namespace op_graphic_matrix_test_data;
    // matrix translate
    {
        auto id44 = to_tensor(x_identity<float, 4, 4>());
        float th = float((45.0f / 180) * std::numbers::pi);

        using T = decltype(id44);
        {
            vec3f to(translate_vec);
            auto trans = graphic::translate(id44, to);
            assert(logic::allclose(trans, translate));
        }

        {
            vec4f to0({translate_vec[0], translate_vec[1], translate_vec[2], 1});
            auto trans0 = graphic::translate(id44, to0);
            assert(logic::allclose(trans0, translate));
        }

        {
            using namespace views::shape_slc;
            vec3f to0({1, 0, 0});
            auto rotate0 = graphic::rotation_from_axis(to0, th);
            assert(logic::allclose(rotate0, rotX45));

            auto axis_angle = graphic::axis_from_rotation(rotate0);
            auto axis = x_slice<_lranges<_lrange2<0, 3>>>(axis_angle);
            auto th0 = get<3>(axis_angle);
            assert(logic::allclose(axis, to0));
            assert(logic::allclose(th0, th));
        }

        {
            auto rot = graphic::rotation2D(th);
            repr(rot);
        }

        {
            auto rot = graphic::rotationX(th);
            repr(rot);
        }

        {
            auto rot = graphic::rotationY(th);
            repr(rot);
        }

        {
            auto rot = graphic::rotationZ(th);
            repr(rot);
        }
    }
}