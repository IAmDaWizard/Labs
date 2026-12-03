cmake_minimum_required(VERSION 4.1)
project(Labs LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_SANITIZERS "Enable sanitizers" ON)

add_compile_options(
        -Wall #warnings
        -Wextra #more warnings
        -Wpedantic #check non-standart extensions
        -g #debugging info
#        -fsanitize=address,undefined #memory errors, detect undefined behavior
        -fno-omit-frame-pointer #call stack
)

if (ENABLE_SANITIZERS)
    add_compile_options(-fsanitize=address,undefined)
    add_link_options(-fsanitize=address,undefined)
endif ()

find_package(GTest QUIET)
if (NOT GTest_FOUND)
    include(FetchContent)
    FetchContent_Declare(
            googletest
            GIT_REPOSITORY https://github.com/google/googletest.git
            GIT_TAG v1.15.2
    )
    FetchContent_MakeAvailable(googletest)
endif ()

enable_testing()
add_subdirectory(lab_01)
add_subdirectory(lab_02)
add_subdirectory(lab_03)
add_subdirectory(lab_04)
add_subdirectory(lab_05)