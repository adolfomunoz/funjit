cmake_minimum_required(VERSION 3.12)
project(funjit)

list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR})

include(Paths)
include(Compiler)
include(CTest)

add_executable(square-root examples/square-root.cc)

add_executable(float-expression experiments/float-expression.cc)
add_executable(sections experiments/sections.cc)
add_executable(typeclasses experiments/typeclasses.cc)

if(BUILD_TESTING)
    add_custom_target(funjit-tests)
    file(GLOB test_sources CONFIGURE_DEPENDS "test/*.cc")
    foreach(source IN LISTS test_sources)
        get_filename_component(name "${source}" NAME_WE)
        add_executable("${name}" "${source}")
        add_dependencies(funjit-tests "${name}")
        # Each JIT invocation writes the same filenames in its working directory.
        set(test_dir "${CMAKE_CURRENT_BINARY_DIR}/test/${name}")
        file(MAKE_DIRECTORY "${test_dir}")
        add_test(NAME "${name}" COMMAND "${name}" WORKING_DIRECTORY "${test_dir}")
    endforeach()
endif()
