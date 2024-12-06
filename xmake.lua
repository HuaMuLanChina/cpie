add_rules("mode.debug", "mode.release")
set_languages("c99", "c++20")
set_encodings("source:utf-8", "target:utf-8")

-- add_requires("eigen")
-- add_requires("opencv")

includes("example")
includes("test")
-- includes("test_adaptor")