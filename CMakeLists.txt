cmake_minimum_required(VERSION 3.14)
project(arkanoid3d LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Сначала ищем установленный GLFW, если его нет - скачиваем и собираем вместе с проектом
find_package(glfw3 3.3 QUIET)

if(NOT glfw3_FOUND)
    message(STATUS "GLFW not found, downloading sources")
    include(FetchContent)
    set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG 3.4
        GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(glfw)
endif()

add_executable(arkanoid3d
    src/main.cpp
    src/game.cpp
    src/glfuncs.cpp
    src/mesh.cpp
    src/shader.cpp
)

target_link_libraries(arkanoid3d PRIVATE glfw)

if(MSVC)
    # исходники в UTF-8 (русские строки в заголовке окна)
    target_compile_options(arkanoid3d PRIVATE /utf-8 /W3)
else()
    target_compile_options(arkanoid3d PRIVATE -Wall -Wextra)
endif()
