#include "adapt_eigenT.hpp"

#include "mpl/adaptor/eigen.hpp"
#include "mpl/operators.hpp" //using namespace operators;
#include "mpl/alg.hpp"
#include "mpl/functional.hpp"
#include "mpl/operation/linalg/matrix.hpp"
#include <chrono>
#include <iomanip>

#define CPIE_USE_CUSTOM_MAKE
namespace cpie::traits
{
    template <typename Type, t_dimension Rows, t_dimension Cols>
    struct make<Type, shape_idx::shape<Rows, Cols>>
    {
        using type = Eigen::Matrix<Type, Rows, Cols>;
    };
} // namespace cpie::traits

void test_custom()
{
    auto x = cpie::x_Reshape<2, -1>(cpie::x_arange<float, 6.f>());
    // auto y = cpie::to_tensor(x);
    // cpie::repr(y);
}
#undef CPIE_USE_CUSTOM_MAKE

using namespace cpie;

#define REPEAT 1000

void test_adaptor_eigen()
{
    Eigen::Vector3f v{1, 2, 3};
    const Eigen::Vector3f cv{2, 3, 4};

    std::cout << "is_tensor_like_v<Eigen::Vector3f>:" << is_tensor_like_v<Eigen::Vector3f> << std::endl;
    std::cout << "is_const_v<Eigen::Vector3f>:" << is_const_v<Eigen::Vector3f> << std::endl;
    std::cout << "is_bijective_v<Eigen::Vector3f>:" << is_bijective_v<Eigen::Vector3f> << std::endl;
    std::cout << "is_contiguous_v<Eigen::Vector3f>:" << is_contiguous_v<Eigen::Vector3f> << std::endl;
    std::cout << "is_view_v<Eigen::Vector3f>:" << is_view_v<Eigen::Vector3f> << std::endl;
    std::cout << "type_name<Eigen::Vector3f>:" << type_name<Eigen::Vector3f> << std::endl;

    std::cout << "------------------------------------" << std::endl;

    std::cout << "is_tensor_like_v<const Eigen::Vector3f>:" << is_tensor_like_v<const Eigen::Vector3f> << std::endl;
    std::cout << "is_const_v<const Eigen::Vector3f>:" << is_const_v<const Eigen::Vector3f> << std::endl;
    std::cout << "is_bijective_v<const Eigen::Vector3f>:" << is_bijective_v<const Eigen::Vector3f> << std::endl;
    std::cout << "is_contiguous_v<const Eigen::Vector3f>:" << is_contiguous_v<const Eigen::Vector3f> << std::endl;
    std::cout << "is_view_v<const Eigen::Vector3f>:" << is_view_v<const Eigen::Vector3f> << std::endl;
    std::cout << "type_name<const Eigen::Vector3f>:" << type_name<const Eigen::Vector3f> << std::endl;

    {
        auto x = to_tensor(v);
    }

    {
        test_custom();
    }

    {
        std::cout << "-----------------add------------------" << std::endl;
        using namespace operators;
        auto x = v + cv;
    }

    {
        Eigen::Matrix4f m4;
        auto rg = x_arange<float, 0.f, 16.f>();
        alg::inplace_element_wise_op<functional::binary::pick_2nd>(m4, rg);
        auto x = (m4 * m4).eval();
        auto y = linalg::matmul(m4, m4);
    }

    {
        Eigen::Matrix4f m4;
        auto rg = x_arange<float, 0.f, 16.f>();
        alg::inplace_element_wise_op<functional::binary::pick_2nd>(m4, rg);

        auto start = std::chrono::high_resolution_clock::now();
        std::ios_base::sync_with_stdio(false);
        for (int i = 0; i < REPEAT; i++)
        {
            auto m = (m4 * (m4 + m4)).eval();
        }
        auto end = std::chrono::high_resolution_clock::now();

        double time_taken = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();

        time_taken *= 1e-9;

        std::cout << "Time taken by eigen program is : " << std::fixed
                  << time_taken << std::setprecision(12);
        std::cout << " sec" << std::endl;
    }

    {
        Eigen::Matrix4f m4;
        auto rg = x_arange<float, 0.f, 16.f>();
        alg::inplace_element_wise_op<functional::binary::pick_2nd>(m4, rg);

        auto start = std::chrono::high_resolution_clock::now();
        std::ios_base::sync_with_stdio(false);
        for (int i = 0; i < REPEAT; i++)
        {
            auto x = x_add(m4, m4);
            auto y = linalg::matmul(m4, x);
        }
        auto end = std::chrono::high_resolution_clock::now();

        double time_taken = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();

        time_taken *= 1e-9;

        std::cout << "Time taken by cpie program is : " << std::fixed
                  << time_taken << std::setprecision(12);
        std::cout << " sec" << std::endl;
    }

    {
        Eigen::Matrix<float, 10, 10> m4;
        auto rg = x_arange<float, 0.f, 57.f>();
        alg::inplace_element_wise_op<functional::binary::pick_2nd>(m4, rg);

        auto start = std::chrono::high_resolution_clock::now();
        std::ios_base::sync_with_stdio(false);
        for (int i = 0; i < REPEAT; i++)
        {
            auto m = (m4 * (m4 + m4)).eval();
        }
        auto end = std::chrono::high_resolution_clock::now();

        double time_taken = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();

        time_taken *= 1e-9;

        std::cout << "Time taken by eigen program is : " << std::fixed
                  << time_taken << std::setprecision(12);
        std::cout << " sec" << std::endl;
    }

    {
        // std::cout << shape_idx::map_indices_2_linear_v<shape_idx::shape<56,56>,17,49> << std::endl;
        Eigen::Matrix<float, 10, 10> m4;
        auto rg = x_arange<float, 0.f, 57.f>();
        alg::inplace_element_wise_op<functional::binary::pick_2nd>(m4, rg);

        auto start = std::chrono::high_resolution_clock::now();
        std::ios_base::sync_with_stdio(false);
        for (int i = 0; i < REPEAT; i++)
        {
            auto x = x_add(m4, m4);
            auto y = linalg::matmul(m4, x);
        }
        auto end = std::chrono::high_resolution_clock::now();

        double time_taken = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();

        time_taken *= 1e-9;

        std::cout << "Time taken by cpie program is : " << std::fixed
                  << time_taken << std::setprecision(12);
        std::cout << " sec" << std::endl;
    }
}