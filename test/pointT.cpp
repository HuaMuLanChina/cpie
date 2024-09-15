#include <iostream>
#include <format>
#include <cassert>
#include "pointT.hpp"
#include "mpl/alg.hpp"
#include "mpl/math.hpp"
#include "mpl/shape.hpp"
#include "mpl/pointxx.hpp"

#pragma region test_point
void test_point2f()
{
    float x0 = 1.1f, y0 = 2.2f;
    float x1 = x0 + 1, y1 = y0 + 1;

    float dx, dy, dz, dw, od;
    dx = (x0 - x1);
    dy = (y0 - y1);
    od = std::sqrt(dx * dx + dy * dy);

    std::cout << std::endl;
    /*constructor*/
    cpie::mpl::point2f tp0;
    cpie::mpl::point2f tp1({.1f, 3.2f});
    std::cout << std::format("----{}----", typeid(tp0).name())  << std::endl;
    assert(tp1.x() == .1f);
    assert(tp1.y() == 3.2f);

    /*get set*/
    std::cout << std::format("{},{}---------{},{}", x0 , y0 , x1 , y1)  << std::endl;
    tp0.set<0>(x0);
    tp0.set<1>(y0);
    assert(tp0.get<0>() == x0);
    assert(tp0.get<1>() == y0);
    tp1.x(x1);
    tp1.y(y1);
    assert(tp1.x() == x1);
    assert(tp1.y() == y1);

    /*alg distance*/
    auto d = cpie::mpl::alg::distance(tp0, tp1);
    assert(float(d) == od);
    std::cout << "distance:" << float(d) << ":" << d.sq << ":" << od << std::endl;
    /*inplace add*/
    cpie::mpl::alg::inplace_element_wise_op<std::plus>(tp0, tp1);
    std::cout << std::format("{},{}---add---{},{}", tp0.get<0>() , tp0.get<1>() , (x0 + x1) , (y0 + y1))  << std::endl;
    assert(tp0.get<0>() == (x0 + x1));
    assert(tp0.get<1>() == (y0 + y1));

    cpie::mpl::alg::inplace_element_wise_op<std::plus>(tp0, 1.0);
    std::cout << std::format("{},{}---add---{},{}", tp0.get<0>() , tp0.get<1>() , (x0 + x1 + 1) , (y0 + y1 + 1))  << std::endl;
    assert(tp0.get<0>() == (x0 + x1 + 1));
    assert(tp0.get<1>() == (y0 + y1 + 1));
}

void test_point3f()
{
    float x0 = 1.1f, y0 = 2.2f, z0 = 3.3f;
    float x1 = x0 + 1, y1 = y0 + 1, z1 = z0 + 1;

    float dx, dy, dz, dw, od;
    dx = (x0 - x1);
    dy = (y0 - y1);
    dz = (z0 - z1);
    od = std::sqrt(dx * dx + dy * dy + dz * dz);

    std::cout << std::endl;
    /*constructor*/
    cpie::mpl::point3f tp0;
    cpie::mpl::point3f tp1(2.1f, 3.1f, 4.1f);
    std::cout << std::format("----{}----", typeid(tp0).name())  << std::endl;
    assert(tp1.x() == 2.1f);
    assert(tp1.y() == 3.1f);
    assert(tp1.z() == 4.1f);
    /*get set*/
    std::cout << std::format("{},{},{}---------{},{},{}", x0 , y0 , z0 , x1 , y1 , z1 ) << std::endl;
    tp0.set<0>(x0);
    tp0.set<1>(y0);
    tp0.set<2>(z0);
    assert(tp0.get<0>() == x0);
    assert(tp0.get<1>() == y0);
    assert(tp0.get<2>() == z0);
    tp1.x(x1);
    tp1.y(y1);
    tp1.z(z1);
    assert(tp1.get<0>() == x1);
    assert(tp1.get<1>() == y1);
    assert(tp1.get<2>() == z1);
    std::cout << std::format("{},{},{}---------{},{},{}", tp0.get<0>() , tp0.get<1>() , tp0.get<2>() , tp1.get<0>() , tp1.get<1>() , tp1.get<2>())  << std::endl;

    /*alg distance*/
    // auto d = cpie::mpl::alg::distance(tp0, tp1);
    // dx = (tp0.get<0>() - tp1.get<0>());
    // dy = (tp0.get<1>() - tp1.get<1>());
    // dz = (tp0.get<2>() - tp1.get<2>());
    // std::cout << "distance:" << float(d) << ":" << d.sq << ":" << od << std::endl;
    // assert(float(d) == od);

    /*inplace add*/
    cpie::mpl::alg::inplace_element_wise_op<std::plus>(tp0, tp1);
    std::cout << std::format("{},{},{}---add---{},{},{}", tp0.get<0>() , tp0.get<1>() , tp0.get<2>() , (x0 + x1) , (y0 + y1) , (z0 + z1))  << std::endl;
    assert(tp0.x() == (x0 + x1));
    assert(tp0.y() == (y0 + y1));
    assert(tp0.z() == (z0 + z1));
}

void test_point4f()
{
    float x0 = 1.1f, y0 = 2.2f, z0 = 3.3f, w0 = 4.4f;
    float x1 = x0 + 1, y1 = y0 + 1, z1 = z0 + 1, w1 = w0 + 1;

    float dx, dy, dz, dw, od;
    dx = (x0 - x1);
    dy = (y0 - y1);
    dz = (z0 - z1);
    dw = (w0 - w1);
    od = std::sqrt(dx * dx + dy * dy + dz * dz + dw * dw);

    std::cout << std::endl;
    /*constructor*/
    cpie::mpl::point4f tp0{};
    cpie::mpl::point4f tp1(2.1f, 3.1f, 4.1f, 0.5f);
    std::cout << std::format("----{}----", typeid(tp0).name())  << std::endl;
    assert(tp0.x() == 0);
    assert(tp0.y() == 0);
    assert(tp0.z() == 0);
    assert(tp0.w() == 0);
    assert(tp1.x() == 2.1f);
    assert(tp1.y() == 3.1f);
    assert(tp1.z() == 4.1f);
    assert(tp1.w() == 0.5f);
    /*get set*/
    std::cout << std::format("{},{},{},{}---------{},{},{},{}", x0 , y0 , z0 , w0 , x1 , y1 , z1 , w1 ) << std::endl;
    tp0.set<0>(x0);
    tp0.set<1>(y0);
    tp0.set<2>(z0);
    tp0.set<3>(w0);

    assert(tp0.get<0>() == x0);
    assert(tp0.get<1>() == y0);
    assert(tp0.get<2>() == z0);
    assert(tp0.get<3>() == w0);

    tp1.x(x1);
    tp1.y(y1);
    tp1.z(z1);
    tp1.w(w1);
    assert(tp1.x() == x1);
    assert(tp1.y() == y1);
    assert(tp1.z() == z1);
    assert(tp1.w() == w1);

    std::cout << std::format("{},{},{},{}---------{},{},{},{}", tp0.get<0>() , tp0.get<1>() , tp0.get<2>() , tp0.get<3>() , tp1.get<0>() , tp1.get<1>() , tp1.get<2>() , tp1.get<3>())  << std::endl;

    // /*alg distance*/
    // auto d = cpie::mpl::alg::distance(tp0, tp1);
    // std::cout << "distance:" << float(d) << ":" << d.sq << ":" << od << std::endl;
    // assert(float(d) == od);

    /*inplace add*/
    cpie::mpl::alg::inplace_element_wise_op<std::plus>(tp0, tp1);
    std::cout << std::format("{},{},{},{}---add---{},{},{},{}", tp0.get<0>() , tp0.get<1>() , tp0.get<2>() , tp0.get<3>() , (x0 + x1) , (y0 + y1) , (z0 + z1) , (w0 + w1))  << std::endl;

    assert(tp0.x() == (x0 + x1));
    assert(tp0.y() == (y0 + y1));
    assert(tp0.z() == (z0 + z1));
    assert(tp0.w() == (w0 + w1));
}

void test_point5f()
{

    float x0 = 1.1f, y0 = 2.2f, z0 = 3.3f, w0 = 4.4f, u0 = 5.5f;
    float x1 = x0 + 1, y1 = y0 + 1, z1 = z0 + 1, w1 = w0 + 1, u1 = u0 + 1;

    float dx, dy, dz, dw, du, od;
    dx = (x0 - x1);
    dy = (y0 - y1);
    dz = (z0 - z1);
    dw = (w0 - w1);
    du = (u0 - u1);
    od = std::sqrt(dx * dx + dy * dy + dz * dz + dw * dw + du * du);

    std::cout << std::endl;
    /*constructor*/
    cpie::mpl::point<float, cpie::mpl::cs::cartesian, 5> tp0{}; // zero initialization
    cpie::mpl::point<float, cpie::mpl::cs::cartesian, 5> tp1({x0, 3.1f, 4.1f, 0.5f, 3.0f});
    std::cout << std::format("----{}----", typeid(tp0).name())  << std::endl;
    assert(tp0.get<0>() == 0);
    assert(tp0.get<1>() == 0);
    assert(tp0.get<2>() == 0);
    assert(tp0.get<3>() == 0);
    assert(tp0.get<4>() == 0);

    assert(tp1.get<0>() == x0);
    assert(tp1.get<1>() == 3.1f);
    assert(tp1.get<2>() == 4.1f);
    assert(tp1.get<3>() == 0.5f);
    assert(tp1.get<4>() == 3.0f);
    /*get set*/
    std::cout << std::format("{},{},{},{},{}---------{},{},{},{},{}", tp0.get<0>() , tp0.get<1>() , tp0.get<2>() , tp0.get<3>() , tp0.get<4>() , tp1.get<0>() , tp1.get<1>() , tp1.get<2>() , tp1.get<3>() , cpie::mpl::get<4>(tp1) ) << std::endl;
    std::cout << std::format("{},{},{},{},{}---------{},{},{},{},{}", x0 , y0 , z0 , w0 , u0 , x1 , y1 , z1 , w1 , u1)  << std::endl;
    // tp0.set<0>(x0);
    cpie::mpl::set<0>(tp0, x0);
    tp0.set<1>(y0);
    tp0.set<2>(z0);
    tp0.set<3>(w0);
    tp0.set<4>(u0);

    assert(tp0.get<0>() == x0);
    assert(tp0.get<1>() == y0);
    assert(tp0.get<2>() == z0);
    assert(tp0.get<3>() == w0);
    assert(tp0.get<4>() == u0);

    tp1.x(x1);
    tp1.y(y1);
    tp1.z(z1);
    tp1.w(w1);
    tp1.set<4>(u1);

    assert(tp1.get<0>() == x1);
    assert(tp1.get<1>() == y1);
    assert(tp1.get<2>() == z1);
    assert(tp1.get<3>() == w1);
    assert(tp1.get<4>() == u1);

    const size_t n = 4;
    tp1.template set<n>(u1);
    std::cout << std::format("{},{},{},{},{}---------{},{},{},{},{}", tp0.get<0>() , tp0.get<1>() , tp0.get<2>() , tp0.get<3>() , tp0.get<4>() , tp1.get<0>() , tp1.get<1>() , tp1.get<2>() , tp1.get<3>() , cpie::mpl::get<4>(tp1) ) << std::endl;

    // /*alg distance*/
    // auto d = cpie::mpl::alg::distance(tp0, tp1);
    // std::cout << "distance:" << float(d) << ":" << d.sq << ":" << od << std::endl;
    // assert(float(d) == od);

    /*inplace add*/
    cpie::mpl::alg::inplace_element_wise_op<std::plus>(tp0, tp1);
    std::cout << std::format("{},{},{},{},{}---add---{},{},{},{},{}", tp0.get<0>() , tp0.get<1>() , tp0.get<2>() , tp0.get<3>() , tp0.get<4>() , (x0 + x1) , (y0 + y1) , (z0 + z1) , (w0 + w1) , (u0 + u1) ) << std::endl;

    assert(tp0.get<0>() == (x0 + x1));
    assert(tp0.get<1>() == (y0 + y1));
    assert(tp0.get<2>() == (z0 + z1));
    assert(tp0.get<3>() == (w0 + w1));
    assert(tp0.get<4>() == (u0 + u1));
}

void test_math()
{
    float x0 = 1.1f, y0 = 2.2f, z0 = 3.3f;
    float x1 = x0 + 1, y1 = y0 + 1, z1 = z0 + 1;
    float dot = x0 * x1 + y0 * y1 + z0 * z1;

    using namespace cpie::mpl;

    std::cout << std::endl;
    std::cout << "}----test_math----{" << std::endl;

    cpie::mpl::point3f tp0(x0, y0, z0);
    cpie::mpl::point3f tp1(x1, y1, z1);

    cpie::mpl::alg::inplace_element_wise_op<std::plus>(tp0, 2.0f);
    std::cout << std::format("math::inplace_element_wise_op<std::plus>({}, {})", get_type_name(tp0) , get_type_name(2.0f))  << std::endl;
    std::cout << std::format("{},{},{}---add---{},{},{}" , tp0.get<0>() , tp0.get<1>() , tp0.get<2>() , (x0 + 2) , (y0 + 2) , (z0 + 2)) << std::endl;
    assert(tp0.get<0>() == (x0 + 2));
    assert(tp0.get<1>() == (y0 + 2));
    assert(tp0.get<2>() == (z0 + 2));

    tp0.x(x0);
    tp0.y(y0);
    tp0.z(z0);
    cpie::mpl::alg::inplace_element_wise_op<std::multiplies>(tp0, tp1);
    std::cout << std::format("math::inplace_element_wise_op<std::multiplies>({}, {})", get_type_name(tp0) , get_type_name(tp1))  << std::endl;
    std::cout << std::format("{},{},{}---mul---{},{},{}", tp0.get<0>() , tp0.get<1>() , tp0.get<2>() , (x0 * x1) , (y0 * y1) , (z0 * z1))  << std::endl;
    assert(tp0.get<0>() == (x0 * x1));
    assert(tp0.get<1>() == (y0 * y1));
    assert(tp0.get<2>() == (z0 * z1));

    tp0.x(x0);
    tp0.y(y0);
    tp0.z(z0);
    cpie::mpl::alg::inplace_element_wise_op<std::multiplies>(tp0, 2.0f);
    std::cout << std::format("math::inplace_element_wise_op<std::multiplies>({}, {})", get_type_name(tp0) , get_type_name(2.0f) ) << std::endl;
    std::cout << std::format("{},{},{}---mul---{},{},{}", tp0.get<0>() , tp0.get<1>() , tp0.get<2>() , (x0 * 2) , (y0 * 2) , (z0 * 2))  << std::endl;
    assert(tp0.get<0>() == (x0 * 2));
    assert(tp0.get<1>() == (y0 * 2));
    assert(tp0.get<2>() == (z0 * 2));

    tp0.x(x0);
    tp0.y(y0);
    tp0.z(z0);
    cpie::mpl::alg::inplace_element_wise_op<std::minus>(tp0, tp1);
    std::cout << std::format("math::inplace_element_wise_op<std::multiplies>({}, {})", get_type_name(tp0) , get_type_name(tp1))  << std::endl;
    std::cout << std::format("{},{},{}---sub---{},{},{}" , tp0.get<0>() , tp0.get<1>() , tp0.get<2>() , (x0 - x1) , (y0 - y1) , (z0 - z1)) << std::endl;
    assert(tp0.get<0>() == (x0 - x1));
    assert(tp0.get<1>() == (y0 - y1));
    assert(tp0.get<2>() == (z0 - z1));

    tp0.x(x0);
    tp0.y(y0);
    tp0.z(z0);
    cpie::mpl::alg::inplace_element_wise_op<std::minus>(tp0, 1.0f);
    std::cout << std::format("math::inplace_element_wise_op<std::minus>({}, {})", get_type_name(tp0) , get_type_name(1.0f))  << std::endl;
    std::cout << std::format("{},{},{}---sub---{},{},{}" , tp0.get<0>() , tp0.get<1>() , tp0.get<2>() , (x0 - 1) , (y0 - 1) , (z0 - 1)) << std::endl;
    assert(tp0.get<0>() == (x0 - 1));
    assert(tp0.get<1>() == (y0 - 1));
    assert(tp0.get<2>() == (z0 - 1));

    tp0.x(x0);
    tp0.y(y0);
    tp0.z(z0);
    cpie::mpl::alg::inplace_element_wise_op<std::divides>(tp0, tp1);
    std::cout << std::format("math::inplace_element_wise_op<std::divides>({}, {})", get_type_name(tp0) , get_type_name(tp1))  << std::endl;
    std::cout << std::format("{},{},{}---div---{},{},{}", tp0.get<0>() , tp0.get<1>() , tp0.get<2>() , (x0 / x1) , (y0 / y1) , (z0 / z1) ) << std::endl;
    assert(tp0.get<0>() == (x0 / x1));
    assert(tp0.get<1>() == (y0 / y1));
    assert(tp0.get<2>() == (z0 / z1));

    tp0.x(x0);
    tp0.y(y0);
    tp0.z(z0);
    cpie::mpl::alg::inplace_element_wise_op<std::divides>(tp0, 2.0f);
    std::cout << std::format("math::inplace_element_wise_op<std::divides>({}, {})" , get_type_name(tp0) , get_type_name(2.0f)) << std::endl;
    std::cout << std::format("{},{},{}---div---{},{},{}" , tp0.get<0>() , tp0.get<1>() , tp0.get<2>() , (x0 / 2) , (y0 / 2) , (z0 / 2)) << std::endl;
    assert(tp0.get<0>() == (x0 / 2));
    assert(tp0.get<1>() == (y0 / 2));
    assert(tp0.get<2>() == (z0 / 2));

    tp0.x(x0);
    tp0.y(y0);
    tp0.z(z0);
    shape_idx::is_vector_v<cpie::mpl::point3f>;
    assert(cpie::mpl::math::dot(tp0, tp1) == dot);
    cpie::mpl::point3f r = cpie::mpl::math::cross(tp0, tp1);
    assert(r.get<0>() == y0*z1 - y1*z0);
    assert(r.get<1>() == z0*x1 - z1*x0);
    assert(r.get<2>() == x0*y1 - x1*y0);
}

void test_point()
{
    test_point2f();
    test_point3f();
    test_point4f();
    test_point5f();
    test_math();
}
#pragma endregion