cmake_minimum_required(VERSION 3.19)
project(srell CXX)

set(lib_SOURCES srell/srell.hpp)

# create the target. equivalent to add_executable, but for libraries
add_library(srell INTERFACE ${lib_SOURCES})

# make the headers available in the include path (accessible with < >).
target_include_directories(srell INTERFACE .)
# add to the proper directories in the solution explorer (eg. Visual Studio)
source_group(lib\\srell FILES ${lib_SOURCES})
