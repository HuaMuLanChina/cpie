#include <iostream>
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

int main()
{
    test_point();
    test_Idx();
    test_shape();
    test_matrix();
    test_vec();
    test_accumulate();
    test_for_shape_i();
    test_slice();
    test_array();
    test_tensor();
    test_shape_view();
}