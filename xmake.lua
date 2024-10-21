set_languages("c99", "c++20")
set_encodings("source:utf-8", "target:utf-8")


target("cpie-test")
    set_kind("binary")
    add_includedirs("./")
    add_cxxflags("clang::-stdlib=libc++")
    add_ldflags("-stdlib=libc++")
    add_files(
        "test/main.cpp",
        "test/tensorT.cpp",
        "test/idx_sequenceT.cpp",
        "test/shapeT.cpp",
        "test/pointT.cpp",
        "test/matrixT.cpp",
        "test/arrayT.cpp",
        "test/sliceT.cpp",
        "test/accumulateT.cpp",
        "test/typelistT.cpp",
        "test/for_shape_iT.cpp",
        "test/shape_viewT.cpp",
        "test/vecT.cpp",
        "test/compiler_macroT.cpp",
        "test/for_broadcasting_iT.cpp",
        "test/exp_transformationT.cpp",
        "test/exp_binaryT.cpp",
        "test/exp_unaryT.cpp",
        "test/exp_transposeT.cpp",
        "test/anyT.cpp",
        "test/allT.cpp",
        "test/sumT.cpp",
        "test/maxT.cpp",
        "test/minT.cpp",
        "test/flattenT.cpp",
        "test/concatenateT.cpp",
        "test/view_subT.cpp"
        )