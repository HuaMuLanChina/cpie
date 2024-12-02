#include "adapt_eigenT.hpp"

#include "mpl/adaptor/eigen.hpp"
#include "mpl/operators.hpp" //using namespace operators;
#include "mpl/alg.hpp"
#include "mpl/functional.hpp"
#include "mpl/operation/linalg/matrix.hpp"

using namespace cpie;

namespace adaptor_eigen_test_data
{
    template <typename Derived>
    void print_size(const Eigen::EigenBase<Derived> &b)
    {
        std::cout << "size (rows, cols): " << b.size() << " (" << b.rows()
                  << ", " << b.cols() << ")" << std::endl;
    }

} // namespace adaptor_eigen_test_data

void test_adaptor_eigen()
{
    using namespace adaptor_eigen_test_data;

    Eigen::Vector3f v{1, 2, 3};
    const Eigen::Vector3f cv{2, 3, 4};

    std::cout << "is_tensor_like_v<Eigen::Vector3f>:" << is_tensor_like_v<Eigen::Vector3f> << std::endl;
    std::cout << "is_const_v<Eigen::Vector3f>:" << is_const_v<Eigen::Vector3f> << std::endl;
    std::cout << "is_bijective_v<Eigen::Vector3f>:" << is_bijective_v<Eigen::Vector3f> << std::endl;
    std::cout << "is_contiguous_v<Eigen::Vector3f>:" << is_contiguous_v<Eigen::Vector3f> << std::endl;
    std::cout << "is_view_v<Eigen::Vector3f>:" << is_view_v<Eigen::Vector3f> << std::endl;
    std::cout << "type_name<Eigen::Vector3f>:" << type_name<Eigen::Vector3f> << std::endl;
    repr(v);

    std::cout << "------------------------------------" << std::endl;

    std::cout << "is_tensor_like_v<const Eigen::Vector3f>:" << is_tensor_like_v<const Eigen::Vector3f> << std::endl;
    std::cout << "is_const_v<const Eigen::Vector3f>:" << is_const_v<const Eigen::Vector3f> << std::endl;
    std::cout << "is_bijective_v<const Eigen::Vector3f>:" << is_bijective_v<const Eigen::Vector3f> << std::endl;
    std::cout << "is_contiguous_v<const Eigen::Vector3f>:" << is_contiguous_v<const Eigen::Vector3f> << std::endl;
    std::cout << "is_view_v<const Eigen::Vector3f>:" << is_view_v<const Eigen::Vector3f> << std::endl;
    std::cout << "type_name<const Eigen::Vector3f>:" << type_name<const Eigen::Vector3f> << std::endl;
    repr(cv);

    {
        std::cout << "-----------------add------------------" << std::endl;
        using namespace operators;
        auto x = v + cv;
        repr(x);
    }

    {
        Eigen::Matrix4f m4;
        auto rg = x_arange<float, 0.f, 16.f>();
        alg::inplace_element_wise_op<functional::binary::pick_2nd>(m4, rg);
        repr(m4);
        auto x = (m4 * m4).eval();
        repr(x);
        auto y = linalg::matmul(m4,m4);
        repr(y);
    }
}