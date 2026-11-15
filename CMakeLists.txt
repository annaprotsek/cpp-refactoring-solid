cmake_minimum_required(VERSION 3.21)
project(RefactoringLab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/utf-8 /W4)
else()
    add_compile_options(-Wall -Wextra)
endif()

# GoogleTest: або з vcpkg (за замовчуванням), або з локальних вихідних кодів (-DLOCAL_GTEST_DIR=...)
if(DEFINED LOCAL_GTEST_DIR)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    add_subdirectory(${LOCAL_GTEST_DIR} ${CMAKE_BINARY_DIR}/googletest EXCLUDE_FROM_ALL)
else()
    find_package(GTest CONFIG REQUIRED)
endif()

enable_testing()
add_subdirectory(part1_library)
add_subdirectory(part2_leaderboard)
