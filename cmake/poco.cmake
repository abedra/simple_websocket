FetchContent_Declare(
    poco
    GIT_SHALLOW TRUE
    GIT_REPOSITORY "https://github.com/pocoproject/poco.git"
    GIT_TAG        "poco-1.15.4-release"
)
# Build only the modules the tests use. Foundation is always built.
set(POCO_MINIMAL_BUILD ON)
set(ENABLE_NET ON)
set(ENABLE_NETSSL ON)
set(ENABLE_CRYPTO ON)
FetchContent_MakeAvailable(poco)
FetchContent_GetProperties(poco)
if (NOT poco_POPULATED)
  FetchContent_Populate(poco)
endif()
