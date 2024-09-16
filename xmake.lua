set_languages("c99", "c++20")
set_encodings("source:utf-8", "target:utf-8")


target("cpie-test")
    set_kind("binary")
    add_includedirs("./")
    add_files(
        "test/main.cpp",
        "test/tensorT.cpp",
        "test/idx_sequenceT.cpp",
        "test/pointT.cpp",
        "test/shapeT.cpp",
        "test/sliceT.cpp",
        "test/matrixT.cpp",
        "test/arrayT.cpp",
        "test/vecT.cpp",
        "test/accumulateT.cpp",
        "test/typelistT.cpp",
        "test/for_shape_iT.cpp",
        "test/shape_viewT.cpp"
        )