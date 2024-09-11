#include <iostream>
#include "geo_common_defines.hpp"
#include "idx_sequenceT.hpp"
#include "pointT.hpp"
#include "tensorT.hpp"
#include "sliceT.hpp"
#include "matrixT.hpp"
#include "arrayT.hpp"
#include "shapeT.hpp"
#include "vecT.hpp"
#include "accumulateT.hpp"

int main()
{
    test_point();
    test_tensor();
    test_Idx();
    test_slice();
    test_array();
    test_shape();
    test_matrix();
    test_vec();
    test_accumulate();
}