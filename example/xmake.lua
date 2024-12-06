target("cpie-test")
    set_kind("binary")
    add_includedirs("../")
    add_cxxflags("clang::-stdlib=libc++","clang::-ftemplate-backtrace-limit=0")
    add_ldflags("-stdlib=libc++")
    add_files(
        "main.cpp"
        )