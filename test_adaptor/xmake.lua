target("cpie-test_adatpor")
    set_kind("binary")
    add_includedirs("../")
    -- add_packages("eigen")
    -- add_packages("opencv")
    add_cxxflags("clang::-stdlib=libc++")
    add_ldflags("-stdlib=libc++")
    add_files(
        "main.cpp",
        "adapt_eigenT.cpp",
        "adapt_eigen_customT.cpp",
        "adapt_opencvT.cpp"
        )