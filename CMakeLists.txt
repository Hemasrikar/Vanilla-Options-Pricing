# Minimum required version of CMake
cmake_minimum_required(VERSION 3.10)

# Project name
project(MyProgram)

# Set C/C++ standards
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

add_compile_options(-Wall -Wextra)

set(SRC_FILES src/main.cpp src/option_pricing_functions.cpp)
add_executable(my_program ${SRC_FILES})

set(SRC_FILES ${CMAKE_SOURCE_DIR}/src/option_pricing_convergence.cpp ${CMAKE_SOURCE_DIR}/src/option_pricing_functions.cpp)
add_executable(option_pricing_convergence ${SRC_FILES})
target_include_directories(option_pricing_convergence PUBLIC ${CMAKE_SOURCE_DIR}/src)

# expose project root directory to source code so it can find the files
add_definitions(-DPROJECT_ROOT_DIR="${CMAKE_SOURCE_DIR}")
add_executable(generate_convergence_output ${CMAKE_SOURCE_DIR}/src/generate_convergence_output.cpp ${CMAKE_SOURCE_DIR}/src/capture_output.cpp)
target_include_directories(generate_convergence_output PUBLIC ${CMAKE_SOURCE_DIR}/src)

####################### TESTING STUFF STARTS HERE ###########################################################

enable_testing()
add_subdirectory(tests)