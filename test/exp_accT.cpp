#include "exp_accT.hpp"

#include <cassert>
#include "mpl/tensor.hpp"
#include "mpl/op_logic.hpp"

using namespace cpie;

namespace exp_accT_test_data
{
    static const float row_major[2][3][4] = {0, 1, 2, 3, 10, 11, 12, 13, 20, 21, 22, 23, 100, 101, 102, 103, 110, 111, 112, 113, 120, 121, 122, 123};
    static const float acc0[3][4] = {100, 102, 104, 106, 120, 122, 124, 126, 140, 142, 144, 146};
    static const float acc1[2][4] = {30, 33, 36, 39, 330, 333, 336, 339};
    static const float acc2[2][3] = {6, 46, 86, 406, 446, 486};
} // namespace exp_accT_test_data

void test_exp_acc()
{
    using namespace exp_accT_test_data;
    using namespace operators::pipes;

    //--------------------aixs=0--------------------
    {
        auto x = x_acc<0, std::plus>(row_major);
        assert(logic::allclose(x, acc0));
    }

    {
        auto x = x_Acc<-3, std::plus>(row_major);
        assert(logic::allclose(x, acc0));
    }

    {
        auto x = row_major | x_acc<0, std::plus>();
        assert(logic::allclose(x, acc0));
    }

    {
        auto x = row_major | x_Acc<-3, std::plus>();
        assert(logic::allclose(x, acc0));
    }

    {
        auto x = x_acc<0>(row_major, std::plus<float>{});
        assert(logic::allclose(x, acc0));
    }

    {
        auto x = row_major | x_acc<0>(std::plus<float>{});
        assert(logic::allclose(x, acc0));
    }

    {
        auto x = x_Acc<-3>(row_major, std::plus<float>{});
        assert(logic::allclose(x, acc0));
    }

    {
        auto x = row_major | x_Acc<-3>(std::plus<float>{});
        assert(logic::allclose(x, acc0));
    }

    {
        auto x = x_acc<0, true>(row_major, std::plus<float>{});
        static_assert(std::is_same_v<dimension_t<decltype(x)>, shape_idx::shape<1, 3, 4>>);
    }

    {
        auto x = row_major | x_acc<0, true>(std::plus<float>{});
        static_assert(std::is_same_v<dimension_t<decltype(x)>, shape_idx::shape<1, 3, 4>>);
    }

    {
        auto x = x_Acc<-3, true>(row_major, std::plus<float>{});
        static_assert(std::is_same_v<dimension_t<decltype(x)>, shape_idx::shape<1, 3, 4>>);
    }

    {
        auto x = row_major | x_Acc<-3, true>(std::plus<float>{});
        static_assert(std::is_same_v<dimension_t<decltype(x)>, shape_idx::shape<1, 3, 4>>);
    }

    //--------------------aixs=1--------------------
    {
        auto x = x_acc<1, std::plus>(row_major);
        assert(logic::allclose(x, acc1));
    }

    {
        auto x = x_Acc<-2, std::plus>(row_major);
        assert(logic::allclose(x, acc1));
    }

    {
        auto x = row_major | x_acc<1, std::plus>();
        assert(logic::allclose(x, acc1));
    }

    {
        auto x = row_major | x_Acc<-2, std::plus>();
        assert(logic::allclose(x, acc1));
    }

    {
        auto x = x_acc<1>(row_major, std::plus<float>{});
        assert(logic::allclose(x, acc1));
    }

    {
        auto x = row_major | x_acc<1>(std::plus<float>{});
        assert(logic::allclose(x, acc1));
    }

    {
        auto x = x_Acc<-2>(row_major, std::plus<float>{});
        assert(logic::allclose(x, acc1));
    }

    {
        auto x = row_major | x_Acc<-2>(std::plus<float>{});
        assert(logic::allclose(x, acc1));
    }

    {
        auto x = x_acc<1, true>(row_major, std::plus<float>{});
        static_assert(std::is_same_v<dimension_t<decltype(x)>, shape_idx::shape<2, 1, 4>>);
    }

    {
        auto x = row_major | x_acc<1, true>(std::plus<float>{});
        static_assert(std::is_same_v<dimension_t<decltype(x)>, shape_idx::shape<2, 1, 4>>);
    }

    {
        auto x = x_Acc<-2, true>(row_major, std::plus<float>{});
        static_assert(std::is_same_v<dimension_t<decltype(x)>, shape_idx::shape<2, 1, 4>>);
    }

    {
        auto x = row_major | x_Acc<-2, true>(std::plus<float>{});
        static_assert(std::is_same_v<dimension_t<decltype(x)>, shape_idx::shape<2, 1, 4>>);
    }

    //--------------------aixs=2--------------------
    {
        auto x = x_acc<2, std::plus>(row_major);
        assert(logic::allclose(x, acc2));
    }

    {
        auto x = x_Acc<-1, std::plus>(row_major);
        assert(logic::allclose(x, acc2));
    }

    {
        auto x = row_major | x_acc<2, std::plus>();
        assert(logic::allclose(x, acc2));
    }

    {
        auto x = row_major | x_Acc<-1, std::plus>();
        assert(logic::allclose(x, acc2));
    }

    {
        auto x = x_acc<2>(row_major, std::plus<float>{});
        assert(logic::allclose(x, acc2));
    }

    {
        auto x = row_major | x_acc<2>(std::plus<float>{});
        assert(logic::allclose(x, acc2));
    }

    {
        auto x = x_Acc<-1>(row_major, std::plus<float>{});
        assert(logic::allclose(x, acc2));
    }

    {
        auto x = row_major | x_Acc<-1>(std::plus<float>{});
        assert(logic::allclose(x, acc2));
    }

    {
        auto x = x_acc<2, true>(row_major, std::plus<float>{});
        static_assert(std::is_same_v<dimension_t<decltype(x)>, shape_idx::shape<2, 3, 1>>);
    }

    {
        auto x = row_major | x_acc<2, true>(std::plus<float>{});
        static_assert(std::is_same_v<dimension_t<decltype(x)>, shape_idx::shape<2, 3, 1>>);
    }

    {
        auto x = x_Acc<-1, true>(row_major, std::plus<float>{});
        static_assert(std::is_same_v<dimension_t<decltype(x)>, shape_idx::shape<2, 3, 1>>);
    }

    {
        auto x = row_major | x_Acc<-1, true>(std::plus<float>{});
        static_assert(std::is_same_v<dimension_t<decltype(x)>, shape_idx::shape<2, 3, 1>>);
    }
}