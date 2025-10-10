cmake_minimum_required(VERSION 3.16)
project(netcfg-gen VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Récupère tous les .cpp sous src/
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cpp)

add_executable(netcfg-gen ${SOURCES})

target_include_directories(netcfg-gen PRIVATE src)

if (MSVC)
  target_compile_options(netcfg-gen PRIVATE /W4)
else()
  target_compile_options(netcfg-gen PRIVATE -Wall -Wextra -Wpedantic)
endif()
