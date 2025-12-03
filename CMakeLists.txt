cmake_minimum_required(VERSION 3.31)
project(Navigation_Server)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_TOOLCHAIN_FILE "H:/vcpkg/scripts/buildsystems/vcpkg.cmake")
set(VCPKG_TARGET_TRIPLET "x64-mingw-dynamic")

if (EXISTS "H:/vcpkg/installed/x64-mingw-dynamic")
    list(APPEND CMAKE_PREFIX_PATH "H:/vcpkg/installed/x64-mingw-dynamic")
endif()

find_package(Boost REQUIRED COMPONENTS filesystem system thread)

add_executable(Navigation_Server main.cpp
        MapDataServer.cpp
        MapDataServer.h
        MapDataThread.cpp
        MapDataThread.h)

target_link_libraries(Navigation_Server PRIVATE
        Boost::boost
        Boost::system
        Boost::filesystem
        Boost::thread
        ws2_32
)