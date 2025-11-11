cmake_minimum_required(VERSION 3.16)
project(bmp-processor C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE
      Debug
      CACHE STRING "Build type (Debug, Release, RelWithDebInfo, MinSizeRel)"
            FORCE)
endif()

set(BUILD_DIR ${CMAKE_BINARY_DIR}/build/${CMAKE_BUILD_TYPE})

include_directories(${PROJECT_SOURCE_DIR}/include)

set(CMAKE_C_FLAGS_DEBUG "-g -Wall -Wextra")
set(CMAKE_C_FLAGS_RELEASE "-O3 -DNDEBUG -Wall -Wextra")

find_package(OpenMP REQUIRED)

file(GLOB_RECURSE SRC_FILES ${PROJECT_SOURCE_DIR}/src/*.c)

add_executable(bmp-processor ${SRC_FILES})
target_link_libraries(bmp-processor m)
target_link_libraries(bmp-processor OpenMP::OpenMP_C)
