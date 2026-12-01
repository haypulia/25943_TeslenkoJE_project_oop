cmake_minimum_required(VERSION 3.14)

project(MusicCatalog VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BUILD_TESTS "Build the tests" ON)

add_subdirectory(my_lib)

add_executable(MusicCatalog main.cpp)

target_link_libraries(MusicCatalog PRIVATE mylib)

if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()