cmake_minimum_required(VERSION 3.16)
project(MyProject)

set(CMAKE_CXX_STANDARD 17)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type (Debug or Release)" FORCE)
endif()

message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")

if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
    set(CMAKE_TOOLCHAIN_FILE "/home/mistergrow/vcpkg/scripts/buildsystems/vcpkg.cmake" CACHE STRING "")
endif()

set(CMAKE_PREFIX_PATH "/home/mistergrow/vcpkg/installed/x64-linux")

find_package(raylib CONFIG REQUIRED)
find_package(glfw3 REQUIRED)

set(BASE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS ${BASE_DIR}/*.cpp)

add_executable(my_project ${SOURCES})

file(GLOB_RECURSE HEADER_DIRS CONFIGURE_DEPENDS ${BASE_DIR}/*.h)
foreach(_header ${HEADER_DIRS})
    get_filename_component(_dir ${_header} DIRECTORY)
    list(APPEND INCLUDE_DIRS ${_dir})
endforeach()
list(REMOVE_DUPLICATES INCLUDE_DIRS)
target_include_directories(my_project PUBLIC ${INCLUDE_DIRS})

target_link_libraries(my_project PRIVATE raylib glfw)
