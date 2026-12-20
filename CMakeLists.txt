cmake_minimum_required(VERSION 3.10)
project(funjit)

list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR})

include(Paths) 
include(Compiler)


###########################################################################################
# TEST
###########################################################################################
add_executable(float-expression test/float-expression.cc)
add_executable(square-root test/square-root.cc)
add_executable(sections test/sections.cc)
add_executable(typeclasses test/typeclasses.cc)
add_executable(application-identity test/application-identity.cc)
