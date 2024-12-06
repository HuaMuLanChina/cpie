#include "adapt_eigen_customT.hpp"
#include "test_adaptor/adaptor/eigen.hpp"

#define CPIE_USE_CUSTOM_MAKE
namespace cpie::traits
{
    template <typename Type, t_dimension R, t_dimension C>
    struct make<Type, shape_idx::shape<R, C>>
    {
        using type = Eigen::Matrix<Type, R, C>;

        template <typename T>
        constexpr auto operator()(T &&v) const
        {
            type r;
            alg::inplace_element_wise_op<functional::binary::pick_2nd>(r, v);
            return r;
        }
    };

} // namespace cpie::traits

void test_eigen_custom()
{
    std::cout << "----------------test_eigen_custom----------------" << std::endl;
    auto x = cpie::x_Reshape<2, -1>(cpie::x_arange<float, 6.f>());
    auto y = cpie::to_tensor(x);
    cpie::repr(y);
}