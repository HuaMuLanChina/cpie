#include "idx_sequenceT.hpp"
#include "pointT.hpp"
#include "tensorT.hpp"
#include "sliceT.hpp"
#include "matrixT.hpp"
#include "arrayT.hpp"
#include "shapeT.hpp"
#include "vecT.hpp"
#include "accumulateT.hpp"
#include "for_shape_iT.hpp"
#include "shape_viewT.hpp"
#include "compiler_macroT.hpp"
#include "for_broadcasting_iT.hpp"
#include "exp_transformationT.hpp"
#include "exp_binaryT.hpp"
#include "exp_unaryT.hpp"
#include "exp_transposeT.hpp"
#include "anyT.hpp"
#include "allT.hpp"
#include "sumT.hpp"
#include "maxT.hpp"
#include "minT.hpp"
#include "flattenT.hpp"
#include "concatenateT.hpp"
#include "view_subT.hpp"

int main(int argc, char *arg[])
{
    test_Idx();
    test_matrix();
    test_slice();
    test_point();
    test_for_shape_i();
    test_vec();
    test_for_broadcasting_i();
    test_tensor();
    test_array();
    test_shape_view();
    test_transformation();
    test_shape();
    test_exp_binary();
    test_exp_unary();
    test_exp_transpose();
    test_any();
    test_all();
    test_sum();
    test_max();
    test_min();
    test_flatten();
    test_accumulate();
    test_concatenate();
    test_view_sub();
    test_compiler_macro();
}