cmake_minimum_required(VERSION 3.20)
project(TP5)

set(CMAKE_CXX_STANDARD 17)

include(GNUInstallDirs)

message(STATUS "PARAMETRAGE DE TP5")


set(HEADERS
    "include/mllist.hpp"
)

set(SOURCES # attention pas de main.c!
)


add_executable(appexe "src/main.cpp" ${SOURCES})
target_include_directories(appexe PUBLIC "include") # pour retrouver fibo