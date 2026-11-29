cmake_minimum_required(VERSION 3.20)
project(TP_NOTE)

set(CMAKE_CXX_STANDARD 17)

include(GNUInstallDirs)


set(HEADERS
    "include/assocstrlist.hpp"
)

set(SOURCES # attention pas de main.c! 
    "src/assocstrlist.cpp"
)

add_executable(appexe "src/main.cpp" ${SOURCES})
target_include_directories(appexe PUBLIC "include") # pour retrouver fibo
