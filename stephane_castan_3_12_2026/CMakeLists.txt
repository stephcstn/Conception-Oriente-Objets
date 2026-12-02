cmake_minimum_required(VERSION 3.20)
project(TP_BOGGLE)

set(CMAKE_CXX_STANDARD 17)

include(GNUInstallDirs)


set(HEADERS
    "include/chrono.hpp" 
)

set(SOURCES # attention pas de main.c!
    "src/chrono.cpp"
)

target_include_directories(appexe PUBLIC "include") # pour retrouver fibo

## parties des tests

enable_testing()

# on cherche la dépendance Google Test (gtest) pour les tests unitaires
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

add_executable(boggle_tests "tests/boggle_tests.cpp" ${SOURCES}) //a changer
target_include_directories(boggle_tests PRIVATE include)
target_link_libraries(boggle_tests PRIVATE GTest::gtest GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(boggle_tests)