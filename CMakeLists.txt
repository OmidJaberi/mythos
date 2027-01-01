cmake_minimum_required(VERSION 3.25)
project(Mythos VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

option(MYTHOS_BUILD_TESTS "Build unit and smoke tests (native only)" ON)
option(MYTHOS_BUILD_EXAMPLES "Build examples" ON)
option(MYTHOS_WARNINGS_AS_ERRORS "Treat warnings in Mythos code as errors" OFF)

include(cmake/CompilerWarnings.cmake)
include(cmake/Executable.cmake)
include(cmake/Dependencies.cmake)

add_subdirectory(engine)
add_subdirectory(apps/sandbox)

if(MYTHOS_BUILD_EXAMPLES)
  add_subdirectory(examples/clear_color)
endif()

if(MYTHOS_BUILD_TESTS AND NOT EMSCRIPTEN)
  enable_testing()
  add_subdirectory(tests)
endif()
