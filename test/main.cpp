#include "idx_sequenceT.hpp"
#include "tensor_pointT.hpp"
#include "tensor_tensorT.hpp"
#include "view_sliceT.hpp"
#include "tensor_matrixT.hpp"
#include "tensor_arrayT.hpp"
#include "shapeT.hpp"
#include "tensor_vecT.hpp"
#include "alg_accumulateT.hpp"
#include "utls_for_shape_iT.hpp"
#include "view_shape_viewT.hpp"
#include "compiler_macroT.hpp"
#include "utls_for_broadcasting_iT.hpp"
#include "exp_transformationT.hpp"
#include "exp_binaryT.hpp"
#include "exp_unaryT.hpp"
#include "view_transposeT.hpp"
#include "exp_identityT.hpp"
#include "exp_arangeT.hpp"
#include "op_logic_anyT.hpp"
#include "op_logic_allT.hpp"
#include "op_math_sumT.hpp"
#include "op_math_maxT.hpp"
#include "op_math_minT.hpp"
#include "view_flattenT.hpp"
#include "view_concatenateT.hpp"
#include "view_subT.hpp"
#include "to_tensorT.hpp"
#include "op_arg_argmaxT.hpp"
#include "op_logic_allcloseT.hpp"
#include "op_linalg_normT.hpp"
#include "exp_constantsT.hpp"
#include "sliceT.hpp"
#include "operator_arithmT.hpp"
#include "operator_bit_wiseT.hpp"
#include "operator_logicT.hpp"
#include "tensor_std_arrayT.hpp"
#include "typelistT.hpp"
#include "view_flipT.hpp"
#include "view_repeatT.hpp"
#include "view_tileT.hpp"
#include "op_math_trigonometryT.hpp"
#include "op_arithmT.hpp"
#include "op_math_hyperbolicT.hpp"
#include "op_logic_comparsT.hpp"
#include "op_logic_boolsT.hpp"
#include "exp_astypeT.hpp"
#include "op_math_arithmT.hpp"
#include "op_graphic_matrixT.hpp"
#include "bigT.hpp"
#include "exp_accT.hpp"
#include "exp_broadcast_toT.hpp"

int main(int argc, char *arg[])
{
    test_Idx();
    test_point();
    test_for_shape_i();
    test_vec();
    test_for_broadcasting_i();
    test_tensor();
    test_array();
    test_transformation();
    test_exp_unary();
    test_any();
    test_all();
    test_sum();
    test_max();
    test_min();
    test_flatten();
    test_exp_binary();
    test_view_shape();
    test_argmax();
    test_accumulate();
    test_shape();
    test_concatenate();
    test_exp_arange();
    test_op_logic_allclose();
    test_math_alg_norm();
    test_exp_constants();
    test_exp_identity();
    test_view_slice();
    test_slice();
    test_std_arrayT();
    test_operator_bit_wise();
    test_operator_logic();
    test_type_list();
    test_view_repeat();
    test_view_tile();
    test_to_tensor();
    test_view_transpose();
    test_view_sub();
    test_view_flip();
    test_math_trigonometry();
    test_operator_arithm();
    test_op_arithm();
    test_math_hyperbolic();
    test_op_logic_compars();
    test_op_logic_bools();
    test_exp_astype();
    test_op_math_arithm();
    test_big();
    test_exp_acc();
    test_exp_broadcast_to();
    test_tensor_matrix();
    test_op_graphic_matrix();
    test_compiler_macro();
}