#include "exp_constantsT.hpp"

#include <cassert>
#include "mpl/tensor.hpp"
#include "mpl/utls/for_shape_i.hpp"

using namespace cpie::mpl;

namespace exp_constantsT_test_data
{
    const static int v0 = 0;
    const static int v1 = 4;

    const static float v2 = 5.f;
    const static float v3 = 7.8f;

    const static double v4 = 45.5;

    using t_shape23 = shape_idx::shape<2, 3>;
    using t_shape234 = shape_idx::shape<2, 3, 4>;

    using t23 = tensor<float, t_shape23>;
    using t234 = tensor<float, t_shape234>;
} // namespace exp_constantsT_test_data;

// like np.ones np.zeros np.ones_like np.zeros_like
void test_exp_constants()
{
    using namespace exp_constantsT_test_data;

    {
        using shape = t_shape23;
        using T = std::decay_t<decltype(v0)>;
        auto x = x_constants<T, v0, shape>();
        static_assert(std::is_same_v<value_type_t<decltype(x)>, T>);
        static_assert(std::is_same_v<dimension_t<decltype(x)>, shape>);
        utls::for_shape_i<shape>(
            [&](auto... i)
            {
                assert(get<i...>(x) == v0);
            });
    }

    {
        using shape = dimension_t<t23>;
        auto t = t23{};
        using T = std::decay_t<decltype(v0)>;
        auto x = x_constants_like<T, v0>(t);
        static_assert(std::is_same_v<value_type_t<decltype(x)>, T>);
        static_assert(std::is_same_v<dimension_t<decltype(x)>, shape>);
        utls::for_shape_i<shape>(
            [&](auto... i)
            {
                assert(get<i...>(x) == v0);
            });
    }

    {
        using shape = t_shape23;
        using T = std::decay_t<decltype(v1)>;
        auto x = x_constants<std::decay_t<decltype(v1)>, v1, shape>();
        static_assert(std::is_same_v<value_type_t<decltype(x)>, T>);
        static_assert(std::is_same_v<dimension_t<decltype(x)>, shape>);
        utls::for_shape_i<shape>(
            [&](auto... i)
            {
                assert(get<i...>(x) == v1);
            });
    }

    {
        using shape = t_shape23;
        using T = std::decay_t<decltype(v2)>;
        auto x = x_constants<std::decay_t<decltype(v2)>, v2, shape>();
        static_assert(std::is_same_v<value_type_t<decltype(x)>, T>);
        static_assert(std::is_same_v<dimension_t<decltype(x)>, shape>);
        utls::for_shape_i<shape>(
            [&](auto... i)
            {
                assert(get<i...>(x) == v2);
            });
    }

    {
        using shape = t_shape234;
        using T = std::decay_t<decltype(v3)>;
        auto x = x_constants<std::decay_t<decltype(v3)>, v3, shape>();
        static_assert(std::is_same_v<value_type_t<decltype(x)>, T>);
        static_assert(std::is_same_v<dimension_t<decltype(x)>, shape>);
        utls::for_shape_i<shape>(
            [&](auto... i)
            {
                assert(get<i...>(x) == v3);
            });
    }

    {
        using shape = t_shape234;
        using T = std::decay_t<decltype(v4)>;
        auto x = x_constants<std::decay_t<decltype(v4)>, v4, t_shape234>();
        static_assert(std::is_same_v<value_type_t<decltype(x)>, T>);
        static_assert(std::is_same_v<dimension_t<decltype(x)>, shape>);
        utls::for_shape_i<shape>(
            [&](auto... i)
            {
                assert(get<i...>(x) == v4);
            });
    }

    {
    }
}