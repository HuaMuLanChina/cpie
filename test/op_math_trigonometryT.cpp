#include "op_math_trigonometryT.hpp"

#include <cassert>
#include <numbers>
#include "mpl/tensor.hpp"
#include "mpl/operators.hpp"
#include "mpl/op_math.hpp"
#include "mpl/op_logic.hpp"

using namespace cpie;

namespace math_trigonometry_test_data
{
    /*
    np.sin(np.array((0., 30., 45., 60., 90.)) * np.pi / 180. )
    #array([ 0.        ,  0.5       ,  0.70710678,  0.8660254 ,  1.        ])
    */
    static const float a[5] = {0., 30., 45., 60., 90.};
    static const double b[5] = {0., 30., 45., 60., 90.};
    static const double r[5] = {0., 0.5, 0.70710678, 0.8660254, 1.};
    static const bool sin_mask[5] = {true, false, true, false, true};

    /*
    np.cos(np.array([0, np.pi/2, np.pi]))
    #array([  1.00000000e+00,   6.12303177e-17,  -1.00000000e+00])
    */
    static const double tcos[3] = {0, std::numbers::pi_v<double> / 2, std::numbers::pi_v<double>};
    static const double tcos_r[3] = {1, 6.12303177e-17, -1};

    /*
    np.tan(np.array([-pi,pi/2,pi]))
    #array([ 1.22464680e-16,  1.63312394e+16, -1.22464680e-16])
    */
    // static const double ttan[3] = {-std::numbers::pi_v<double>, std::numbers::pi_v<double> / 2, std::numbers::pi_v<double>};
    // linux and python
    //  static const double ttan_r[3] = {1.22464680e-16, 1.63312394e+16, -1.22464680e-16};
    // window msvc gcc clang
    //  1.2246063538223773e-16,      16331778728383844,-1.2246063538223773e-16

    static const double ttan[3] = {-std::numbers::pi_v<double>, std::numbers::pi_v<double>};
    static const double ttan_r[3] = {1.22464680e-16, -1.22464680e-16};
    /*
    np.arctan([0, 1])
    #array([ 0.        ,  0.78539816])
    */
    static const double tatan[2] = {0., 1};
    static const double tatan_r[2] = {0., 0.78539816};

    /*
    x = np.array([-1, +1, +1, -1])
    y = np.array([-1, -1, +1, +1])
    np.arctan2(y, x) * 180 / np.pi
    #array([-135.,  -45.,   45.,  135.])
    */
    static const double tatan2_x[4] = {-1, +1, +1, -1};
    static const double tatan2_y[4] = {-1, -1, +1, +1};
    static const double tatan2_r[4] = {-135., -45., 45., 135.};

    /*
    x = np.array([-4,4])
    np.sinc(x)
    #array([-3.89817183e-17, -3.89817183e-17])
    */
    static const double sinc[2] = {-4, 4};
    static const double sinc_r[2] = {-3.89804309e-17, -3.89804309e-17};
} // namespace test_math_tri_test_data

void test_math_trigonometry()
{
    using namespace math_trigonometry_test_data;
    using namespace operators;
    using namespace operators::pipes;

    auto angel_a = a | to_tensor();
    auto angel_b = b | to_tensor();

    {
        auto x = x_sin(angel_a * (std::numbers::pi_v<float> / 180));
        assert(logic::allclose(x, r));
        static_assert(std::is_same_v<float, value_type_t<decltype(x)>>);
    }

    {
        auto x = x_sin(x_deg2rad(angel_a));
        assert(logic::allclose(x, r));
        static_assert(std::is_same_v<float, value_type_t<decltype(x)>>);
    }

    {
        auto x = angel_a * (std::numbers::pi_v<float> / 180) | x_sin();
        assert(logic::allclose(x, r));
        static_assert(std::is_same_v<float, value_type_t<decltype(x)>>);
    }

    {
        auto x = angel_a * (std::numbers::pi_v<float> / 180) | to_tensor();
        auto backup = x | to_tensor();
        auto y = x | i_sin() | x_asin();
        assert(logic::allclose(backup, y));
        assert(logic::allclose(x, r));
    }

    {
        auto x = angel_a * (std::numbers::pi_v<float> / 180) | to_tensor();
        i_sin_m(x, sin_mask | to_tensor()); // tempary mask allowed
        assert(logic::allclose_m(x, r, sin_mask));
    }

    {
        auto x = angel_a * (std::numbers::pi_v<float> / 180) | to_tensor();
        auto &ref = x | i_sin();
        assert(logic::allclose(ref, r));
        static_assert(std::is_same_v<float, value_type_t<decltype(ref)>>);
    }

    {
        auto x = angel_a * (std::numbers::pi_v<float> / 180) | to_tensor();
        x | i_sin_m(sin_mask | to_tensor()); // tempary mask allowed
        assert(logic::allclose_m(x, r, sin_mask));
    }

    {
        auto x = x_sin(angel_b * (std::numbers::pi_v<double> / 180));
        assert(logic::allclose(x, r));
        static_assert(std::is_same_v<long double, value_type_t<decltype(x)>>);
    }

    {
        auto x = x_asin(x_sin(angel_b * (std::numbers::pi_v<double> / 180)));
        assert(logic::allclose(x, angel_b * (std::numbers::pi_v<double> / 180)));
    }

    {
        auto x = angel_b * (std::numbers::pi_v<double> / 180) | x_sin() | x_asin();
        assert(logic::allclose(x, angel_b * (std::numbers::pi_v<double> / 180)));
    }

    {
        auto x = x_cos(tcos);
        assert(logic::allclose(x, tcos_r));
    }

    {
        auto x = x_acos(x_cos(tcos));
        assert(logic::allclose(x, tcos));
    }

    {
        auto x = x_tan(ttan);
        assert(logic::allclose(x, ttan_r));
    }

    {
        auto x = x_atan(tatan);
        assert(logic::allclose(x, tatan_r));
    }

    {
        auto x = x_atan2(tatan2_y, tatan2_x) * 180 / std::numbers::pi_v<double>;
        assert(logic::allclose(x, tatan2_r));
    }

    {
        auto x = (tatan2_y | x_atan2(tatan2_x)) * 180 / std::numbers::pi_v<double>;
        assert(logic::allclose(x, tatan2_r));
    }

    {
        auto x = x_sinc(sinc);
        assert(logic::allclose(x, sinc_r));
    }

    {
        auto x = sinc | x_sinc();
        assert(logic::allclose(x, sinc_r));
    }
}