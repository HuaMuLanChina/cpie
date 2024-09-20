set_languages("c99", "c++20")
set_encodings("source:utf-8", "target:utf-8")

-- add_requires("fmt")


target("cpie-test")
    -- add_packages("fmt")
    set_kind("binary")
    add_includedirs("./")
    -- add_includedirs("/usr/include/c++/12/")
    -- add_includedirs("/usr/include/x86_64-linux-gnu/c++/12/")
    -- add_cxxflags("-stdlib=libc++", {tools = "clang"})
    add_files(
        "test/main.cpp",
        "test/tensorT.cpp",
        "test/idx_sequenceT.cpp",
        "test/shapeT.cpp",
        "test/pointT.cpp",
        "test/matrixT.cpp",
        "test/vecT.cpp",
        "test/arrayT.cpp",
        "test/sliceT.cpp",
        -- "test/accumulateT.cpp",
        "test/typelistT.cpp",
        "test/for_shape_iT.cpp",
        "test/shape_viewT.cpp"
        )