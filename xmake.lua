set_languages("c99", "c++20")
set_encodings("source:utf-8", "target:utf-8")


target("cpie-test")
    set_kind("binary")
    add_includedirs("./")
    add_cxxflags("clang::-stdlib=libc++")
    add_ldflags("-stdlib=libc++")
    add_files(
        "test/main.cpp",
        "test/idx_sequenceT.cpp",
        "test/tensor_tensorT.cpp",
        "test/shapeT.cpp",
        "test/tensor_pointT.cpp",
        "test/tensor_matrixT.cpp",
        "test/tensor_arrayT.cpp",
        "test/view_sliceT.cpp",
        "test/alg_accumulateT.cpp",
        "test/typelistT.cpp",
        "test/view_shape_viewT.cpp",
        "test/tensor_vecT.cpp",
        "test/compiler_macroT.cpp",
        "test/utls_for_broadcasting_iT.cpp",
        "test/utls_for_shape_iT.cpp",
        "test/exp_transformationT.cpp",
        "test/exp_binaryT.cpp",
        "test/exp_unaryT.cpp",
        "test/view_transposeT.cpp",
        "test/exp_identityT.cpp",
        "test/op_logic_anyT.cpp",
        "test/op_logic_allT.cpp",
        "test/op_math_sumT.cpp",
        "test/op_math_maxT.cpp",
        "test/op_math_minT.cpp",
        "test/view_flattenT.cpp",
        "test/view_concatenateT.cpp",
        "test/exp_arangeT.cpp",
        "test/view_subT.cpp",
        "test/to_tensorT.cpp",
        "test/op_arg_argmaxT.cpp",
        "test/op_linalg_normT.cpp",
        "test/op_logic_allcloseT.cpp",
        "test/sliceT.cpp",
        "test/exp_constantsT.cpp",
        "test/tensor_std_arrayT.cpp",
        "test/operator_arithmT.cpp"
        )