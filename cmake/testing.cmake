FetchContent_Declare(
    Catch2
    GIT_SHALLOW    TRUE
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG        v2.13.6)
FetchContent_MakeAvailable(Catch2)
list(APPEND CMAKE_MODULE_PATH ${Catch2_SOURCE_DIR}/contrib)
enable_testing()
include_directories(.)
include_directories(../)
add_executable(simple_websocket_test test/SimpleWebSocketTests.cpp)
# Poco puts every executable in bin/. Keep this one at the top of the build tree.
set_target_properties(simple_websocket_test PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${PROJECT_BINARY_DIR})
target_link_libraries(simple_websocket_test Catch2::Catch2 Poco::NetSSL)
target_compile_options(simple_websocket_test PRIVATE -Wall -Werror -Wno-deprecated-enum-enum-conversion -Wno-implicit-int-float-conversion)
include(CTest)
include(Catch)
catch_discover_tests(simple_websocket_test)