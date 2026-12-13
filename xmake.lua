add_rules("mode.debug", "mode.release")
add_rules("plugin.compile_commands.autoupdate", {outputdir = ".", lsp = "clangd"})

set_toolchains("clang")
set_languages("c++26")
set_warnings("all", "extra", "pedantic")
add_cxflags(
    "-Wshadow",
    "-Wconversion",
    "-Wsign-conversion",
    "-Wnull-dereference",
    "-Wnon-virtual-dtor",
    "-Woverloaded-virtual",
    "-Wold-style-cast"
)
set_policy("build.c++.modules", true)
set_policy("build.c++.modules.std", true)

target("lib")
    set_kind("static")
    add_files("src/lib.cppm", {public = true})

target("problem1")
    set_kind("binary")
    add_deps("lib")
    add_files("src/problem1.cpp")

target("problem1-2")
    set_kind("binary")
    add_deps("lib")
    add_files("src/problem1-2.cpp")

target("problem2")
    set_kind("binary")
    add_deps("lib")
    add_files("src/problem2.cpp")

target("problem2-2")
    set_kind("binary")
    add_deps("lib")
    add_files("src/problem2-2.cpp")

target("problem3")
    set_kind("binary")
    add_deps("lib")
    add_files("src/problem3.cpp")

target("problem3-2")
    set_kind("binary")
    add_deps("lib")
    add_files("src/problem3-2.cpp")