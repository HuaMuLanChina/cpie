#include "view_subT.hpp"

#include <cassert>
#include "mpl/tensor.hpp"
#include "mpl/op_logic.hpp"

using namespace cpie::mpl;

namespace view_subT_test_data
{
    // static only-in-this-file data for testing
    static const float row_major[24] = {0, 1, 2, 3, 10, 11, 12, 13, 20, 21, 22, 23, 100, 101, 102, 103, 110, 111, 112, 113, 120, 121, 122, 123};
    static const float sub10[3][4] = {100, 101, 102, 103, 110, 111, 112, 113, 120, 121, 122, 123};
    static const float sub102[4] = {120, 121, 122, 123};
    using T2134 = tensor<float, shape_idx::shape<2, 1, 3, 4>>;
    using T234 = tensor<float, shape_idx::shape<2, 3, 4>>;
    using T324 = tensor<float, shape_idx::shape<3, 2, 4>>;
    using T24 = tensor<float, shape_idx::shape<2, 4>>;

    static_assert(shape_idx::details::sub_constraintT<dimension_t<T2134>, shape_idx::select<1, 0, 2>>::type::value);
    static_assert(shape_idx::details::sub_constraintT<dimension_t<T2134>, shape_idx::select<1, 0, 2, 1>>::type::value);
    static_assert(!shape_idx::details::sub_constraintT<dimension_t<T2134>, shape_idx::select<1, 0, 2, 1, 2>>::type::value);

} // namespace view_subT_test_data

void test_view_sub()
{
    using namespace view_subT_test_data;
    using namespace operators::pipes;

    {
        T2134 t(row_major);
        auto sub = v_sub<1, 0>(t);
        assert(logic::allclose(sub, sub10));
    }

    {
        T2134 t(row_major);
        auto sub = v_sub<0>(v_sub<1, 0>(t));//nesting
    }

    {
        T2134 t(row_major);
        auto sub = t | v_sub<1, 0>();
        assert(logic::allclose(sub, sub10));
    }

    {
        T2134 t(row_major);
        auto sub = t | v_Sub<shape_idx::aselect<1, -1>>();
        assert(logic::allclose(sub, sub10));
    }

    {
        T2134 t(row_major);
        auto sub = t | v_Sub<1, -1>();
        assert(logic::allclose(sub, sub10));
    }

    {
        T2134 t(row_major);
        auto sub = x_sub<1, 0>(t);
        assert(logic::allclose(sub, sub10));
    }

    {
        T2134 t(row_major);
        auto sub = t | x_sub<1, 0>();
        assert(logic::allclose(sub, sub10));
    }

    {
        T2134 t(row_major);
        auto sub = t | x_Sub<shape_idx::aselect<1, -1>>();
        assert(logic::allclose(sub, sub10));
    }

    {
        T2134 t(row_major);
        auto sub = t | x_Sub<1, -1>();
        assert(logic::allclose(sub, sub10));
    }

    {
        T2134 t(row_major);
        auto sub = v_sub<1, 0, 2>(t);
        assert(logic::allclose(sub, sub102));
    }

    {
        T2134 t(row_major);
        auto sub = t | v_sub<1, 0, 2>();
        assert(logic::allclose(sub, sub102));
    }

    {
        T2134 t(row_major);
        auto sub = x_sub<1, 0, 2>(t);
        assert(logic::allclose(sub, sub102));
    }

    {
        T2134 t(row_major);
        auto sub = t | x_sub<1, 0, 2>();
        assert(logic::allclose(sub, sub102));
    }

    {
        T2134 t(row_major);
        auto sub = v_sub<1, 0, 2, 1>(t);
        assert(get<0>(sub) == 121);
    }

    {
        T2134 t(row_major);
        auto sub = t | v_sub<1, 0, 2, 1>();
        assert(get<0>(sub) == 121);
    }

    {
        T2134 t(row_major);
        auto sub = x_sub<1, 0, 2, 1>(t);
        assert(get<0>(sub) == 121);
    }

    {
        T2134 t(row_major);
        auto sub = t | x_sub<1, 0, 2, 1>();
        assert(get<0>(sub) == 121);
    }
}