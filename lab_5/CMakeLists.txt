cmake_minimum_required(VERSION 3.14)
cmake_policy(SET CMP0167 NEW)  # Silence Boost warning

project(proxy_tests)

include(CTest)

# --- Catch2 ---
include(FetchContent)
FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG        v3.7.1
)
FetchContent_MakeAvailable(Catch2)

# --- Boost (header-only, assuming that's all you need) ---
find_package(Boost REQUIRED)

# --- Threads ---
find_package(Threads REQUIRED)

# --- Proxy library ---
add_library(proxy INTERFACE)
target_include_directories(proxy INTERFACE include)
# Use variable fallback for maximum compatibility
target_link_libraries(proxy INTERFACE ${CMAKE_THREAD_LIBS_INIT})

# --- Tests ---
file(GLOB TESTS tests/*.cpp)
add_executable(tests_proxy ${TESTS})
target_link_libraries(tests_proxy PRIVATE proxy Catch2::Catch2WithMain Boost::boost)

# Enable test discovery
include(Catch)
catch_discover_tests(tests_proxy)
