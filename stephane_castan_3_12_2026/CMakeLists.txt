cmake_minimum_required(VERSION 3.20)
project(TP_CHRONO)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(GNUInstallDirs)

set(HEADERS
    "include/chrono.hpp"
)

set(SOURCES # attention pas de main.cpp !
    "src/chrono.cpp"
)

add_executable(appexe "src/main.cpp" ${SOURCES})
target_include_directories(appexe PUBLIC "include")

## Partie des tests

enable_testing()

# On cherche la dépendance Google Test (gtest) pour les tests unitaires
find_package(GTest QUIET)
if (NOT GTest_FOUND)
    message(STATUS "Google Test not found, downloading...")
    include(FetchContent)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.14.0
    )
    # Force le meme runtime CRT que le projet sous MSVC
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
    message(STATUS "Google Test fetched with success.")
else()
    message(STATUS "Google Test found")
endif()

add_executable(chrono_tests "tests/test_chrono.cpp" ${SOURCES})
target_include_directories(chrono_tests PRIVATE include)
target_link_libraries(chrono_tests PRIVATE GTest::gtest GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(chrono_tests)