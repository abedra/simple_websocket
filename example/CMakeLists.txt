cmake_minimum_required(VERSION 3.26)
project(example)

set(CMAKE_CXX_STANDARD 20)

include(FetchContent)
include(cmake/poco.cmake)
include(cmake/simple_websocket.cmake)

include_directories(${PROJECT_SOURCE_DIR}/src)
add_executable(example bin/main.cpp)
# Poco puts every executable in bin/. Keep this one where the README runs it.
set_target_properties(example PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${PROJECT_BINARY_DIR})
target_link_libraries(example Poco::NetSSL simple_websocket)
target_compile_options(example PRIVATE -Wall -Werror -Wno-deprecated-enum-enum-conversion)