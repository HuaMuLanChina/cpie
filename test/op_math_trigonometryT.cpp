#include "op_math_trigonometryT.hpp"

#include <cassert>
#include "mpl/tensor.hpp"
#include "mpl/operators.hpp"
#include "mpl/op_math.hpp"
#include "mpl/op_logic.hpp"

using namespace cpie::mpl;

namespace math_trigonometry_test_data
{
    /*
    np.sin(np.array((0., 30., 45., 60., 90.)) * np.pi / 180. )
    #array([ 0.        ,  0.5       ,  0.70710678,  0.8660254 ,  1.        ])
    */
    static const float a[5] = {0., 30., 45., 60., 90.};
    static const double b[5] = {0., 30., 45., 60., 90.};
    static const double r[5] = {0., 0.5, 0.70710678, 0.8660254, 1.};
} // namespace test_math_tri_test_data

void test_math_trigonometry()
{
    using namespace math_trigonometry_test_data;
    using namespace operators;
    using namespace operators::pipes;

    auto angel_a = a | to_tensor();
    {
        auto x = x_sin(angel_a * float(M_PI / 180));
        assert(logic::allclose(x, r));
        static_assert(std::is_same_v<float, value_type_t<decltype(x)>>);
    }

    // {
    //     auto x = x_sin(b * M_PI / 180);
    //     repr(x);
    //     static_assert(std::is_same_v<long double, value_type_t<decltype(x)>>);
    // }
}