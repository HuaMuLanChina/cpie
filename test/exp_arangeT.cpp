#include "exp_arangeT.hpp"

#include <cassert>
#include "mpl/tensor.hpp"
#include "mpl/utls/for_range_i.hpp"

using namespace cpie::mpl;

void test_exp_arange()
{
    {
        std::cout << "x_arange<float, .6f>" << std::endl;
        auto x = x_arange<float, .6f>();
        assert(get<0>(x) == 0);
        static_assert(std::is_same_v<dimension_t<decltype(x)>, shape_idx::shape<1>>);
    }

    {
        std::cout << "x_arange<float, 1.6f>" << std::endl;
        auto x = x_arange<float, 1.6f>();
        static_assert(std::is_same_v<dimension_t<decltype(x)>, shape_idx::shape<2>>);
        assert(get<0>(x) == 0);
        assert(get<1>(x) == 1);
    }

    {
        std::cout << "x_arange<int, 6>" << std::endl;
        auto x = x_arange<int, 6>();
        static_assert(std::is_same_v<dimension_t<decltype(x)>, shape_idx::shape<6>>);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(get<i>(x) == i);
            });
    }

    {
        std::cout << "x_arange<int, 0, 6>" << std::endl;
        auto x = x_arange<int, 0, 6>();
        static_assert(std::is_same_v<dimension_t<decltype(x)>, shape_idx::shape<6>>);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(get<i>(x) == i);
            });
    }

    {
        std::cout << "x_arange<int, -6, 6, 2>" << std::endl;
        auto x = x_arange<int, -6, 6, 2>();
        static_assert(std::is_same_v<dimension_t<decltype(x)>, shape_idx::shape<6>>);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(get<i>(x) == -6 + i * 2);
            });
    }
    {
        std::cout << "x_arange<t_dimension, 3, 9, 2>" << std::endl;
        auto x = x_arange<t_dimension, 3, 9, 2>();
        static_assert(std::is_same_v<dimension_t<decltype(x)>, shape_idx::shape<3>>);
        utls::for_range_i<3>(
            [&](auto i)
            {
                assert(get<i>(x) == 3 + i * 2);
            });
    }
    {
        std::cout << "x_arange<float, 0.f, 6.f, 1.f>" << std::endl;
        auto x = x_arange<float, 0.f, 6.f, 1.f>();
        static_assert(std::is_same_v<dimension_t<decltype(x)>, shape_idx::shape<6>>);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(get<i>(x) == i * 1.);
            });
    }
    {
        std::cout << "x_arange<double, 0., 6., 1.>" << std::endl;
        auto x = x_arange<double, 0., 6., 1.>();
        static_assert(std::is_same_v<dimension_t<decltype(x)>, shape_idx::shape<6>>);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(get<i>(x) == i * 1.);
            });
    }
    {
        std::cout << "x_arange<float, 0.f, 0.6f, 0.1f>" << std::endl;
        auto x = x_arange<float, 0.f, 0.6f, 0.1f>();
        // repr(x);
        static_assert(std::is_same_v<dimension_t<decltype(x)>, shape_idx::shape<6>>);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(get<i>(x) == i * 0.1f);
            });
    }
    {
        std::cout << "x_arange<double, 0., 0.6, 0.1>" << std::endl;
        auto x = x_arange<double, 0., 0.6, 0.1>();
        // repr(x);
        static_assert(std::is_same_v<dimension_t<decltype(x)>, shape_idx::shape<6>>);
        utls::for_range_i<6>(
            [&](auto i)
            {
                assert(get<i>(x) == i * 0.1);
            });
    }
    {
        std::cout << "x_arange<double, 0., 0.61, 0.1>" << std::endl;
        auto x = x_arange<double, 0., 0.61, 0.1>();
        // repr(x);
        static_assert(std::is_same_v<dimension_t<decltype(x)>, shape_idx::shape<7>>);
        utls::for_range_i<7>(
            [&](auto i)
            {
                assert(get<i>(x) == i * 0.1);
            });
    }
    {
        std::cout << "x_arange<double, 0., 0.59, 0.1>" << std::endl;
        auto x = x_arange<double, 0., 0.59, 0.1>();
        // repr(x);
        static_assert(std::is_same_v<dimension_t<decltype(x)>, shape_idx::shape<6>>);
        utls::for_range_i<7>(
            [&](auto i)
            {
                assert(get<i>(x) == i * 0.1);
            });
    }
}