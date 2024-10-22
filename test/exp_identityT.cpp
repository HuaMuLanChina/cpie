#include "exp_identityT.hpp"
#include "mpl/tensor.hpp"

using namespace cpie::mpl;

void test_exp_identity()
{
    auto x = x_id<float, 3, 3, 3>();
    repr(x);
}