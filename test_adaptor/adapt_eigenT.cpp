#include "adapt_eigenT.hpp"
#include "mpl/adaptor/eigen.hpp"
#include <iostream>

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

    Eigen::Vector3f v;
    print_size(v);
    // v.asDiagonal() returns a 3x3 diagonal matrix pseudo-expression
    print_size(v.asDiagonal());
}