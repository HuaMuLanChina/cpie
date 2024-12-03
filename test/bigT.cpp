#include "bigT.hpp"

#include "mpl/tensor.hpp"
#include "mpl/op_math.hpp"
#include "mpl/utls/for_broadcasting_i.hpp"

using namespace cpie;

void test_big()
{
    std::cout << "------------------test_big------------------" << std::endl;
    using shape0 = shape_idx::shape<35, 35>;
    using shape1 = shape_idx::shape<1>;

    using T = tensor<float, shape0>;
    using broad_casting_shape = shape_idx::broadcasting_shape_t<shape0, shape1>;
    std::cout << type_name<broad_casting_shape> << std::endl;

    using sel = shape_idx::details::map_linear_2_selectT<broad_casting_shape, 1017>::type;
    std::cout << type_name<sel> << std::endl;
    // using next = shape_idx::inc_t<shape0, shape_idx::select<0, 0>>;
    // std::cout << type_name<next> << std::endl;

    // utls::for_range_i<shape_idx::prod_v<broad_casting_shape>>(
    //     [](auto i)
    //     {
    //         using sel = shape_idx::map_linear_2_select_t<broad_casting_shape,i>;
    //     }
    // );

    // utls::for_shape_i<broad_casting_shape>(
    //     [&](auto... i)
    //     {
    //         using b_sel = shape_idx::select<i...>;
    //     });

    // auto p = T{};
    // auto f = [&](auto... i)
    //             {
    //     return [&, i...](auto... j)
    //     {
    //         set<i...>(p, (get<i...>(p) + get<j...>(1)));
    //     };
    //             });
    // utls::for_broadcasting_i<shape, shape_idx::shape<1>>(f);
}