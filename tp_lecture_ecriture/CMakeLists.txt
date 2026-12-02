cmake_minimum_required(VERSION 3.20)
project(TP4)

set(CMAKE_CXX_STANDARD 17)

set(HEADERS
    "include/inventory.hpp"
)

set(SOURCES # attention pas de main.c!
    "src/inventory.cpp"
)

enable_testing()

find_package(GTest QUIET)
if (NOT GTest_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.14.0
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
endif()

# L'exécutable de test est lié à ta bibliothèque cmd_parser
add_executable(app_tests "tests/test_inventory.cpp")
target_link_libraries(app_tests PRIVATE cmd_parser GTest::gtest GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(app_tests)