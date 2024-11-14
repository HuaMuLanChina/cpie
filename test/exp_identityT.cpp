#include "exp_identityT.hpp"
#include <cassert>
#include "mpl/tensor.hpp"
#include "mpl/utls/for_range_i.hpp"

using namespace cpie::mpl;

namespace exp_identityT_data
{
    const static float i233[18] = {1, 0, 0, 0, 1, 0, 0, 0, 1, 1, 0, 0, 0, 1, 0, 0, 0, 1};
    const static float t233[2][3][3] = {1, 0, 0, 0, 1, 0, 0, 0, 1, 1, 0, 0, 0, 1, 0, 0, 0, 1};
    const static float i243[24] = {1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0};
    const static float i233_off1[18] = {0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0};
    const static float i233_offm1[18] = {0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0};
    const static float i233_offm2[18] = {0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0};
} // namespace exp_identityT_data

void test_exp_identity()
{
    using namespace exp_identityT_data;

    {
        auto x = x_identity<float, 2, 3, 3>();
        utls::for_range_i<18>(
            [&](auto i)
            {
                assert(_get<i>(x) == i233[i]);
            });
    }

    {
        auto x = x_identity<float, 2, 4, 3>();
        utls::for_range_i<24>(
            [&](auto i)
            {
                assert(_get<i>(x) == i243[i]);
            });
    }

    {
        auto x = x_identity<float, shape_idx::shape<2, 3, 3>, 1>();
        utls::for_range_i<18>(
            [&](auto i)
            {
                assert(_get<i>(x) == i233_off1[i]);
            });
    }

    {
        auto x = x_identity<float, shape_idx::shape<2, 3, 3>, -1>();
        utls::for_range_i<18>(
            [&](auto i)
            {
                assert(_get<i>(x) == i233_offm1[i]);
            });
    }

    {
        auto x = x_identity<float, shape_idx::shape<2, 3, 3>, -2>();
        utls::for_range_i<18>(
            [&](auto i)
            {
                assert(_get<i>(x) == i233_offm2[i]);
            });
    }

    {
        auto x = x_identity<float, shape_idx::shape<2, 3, 3>, -3>();
        utls::for_range_i<18>(
            [&](auto i)
            {
                assert(_get<i>(x) == 0);
            });
    }

    {
        using T = double;
        auto x = x_identity_like<T>(t233);
        static_assert(std::is_same_v<T, value_type_t<decltype(x)>>);
        static_assert(std::is_same_v<dimension_t<decltype(t233)>, dimension_t<decltype(x)>>);
        utls::for_range_i<18>(
            [&](auto i)
            {
                assert(_get<i>(x) == i233[i]);
            });
    }
}