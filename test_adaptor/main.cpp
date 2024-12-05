#include "adapt_eigenT.hpp"
#include "adapt_eigen_customT.hpp"
#include "adapt_opencvT.hpp"

int main(int argc, char *arg[])
{
    test_adaptor_eigen();
    test_eigen_custom();
    test_adapt_opencv();
}