#include "exp_astypeT.hpp"
#include "mpl/tensor.hpp"

using namespace cpie;

namespace exp_astype_test_data
{
    static const float a[5] = {0, 1, 2, 3, 4};
} // namespace name

void test_exp_astype()
{
    using namespace exp_astype_test_data;
    using namespace operators;
    using namespace operators::pipes;

    {
        auto x = x_astype<int>(a);
        static_assert(std::is_same_v<value_type_t<decltype(x)>, int>);
    }

    {
        auto x = a | x_astype<int>();
        static_assert(std::is_same_v<value_type_t<decltype(x)>, int>);
    }
}