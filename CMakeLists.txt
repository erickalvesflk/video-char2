cmake_minimum_required(VERSION 3.31)

project(VideoChar VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)

pkg_check_modules(FFMPEG REQUIRED IMPORTED_TARGET
    libavformat
    libavcodec
    libavutil
)

add_executable(VideoChar
    src/main.cpp
)

target_link_libraries(VideoChar PRIVATE
    PkgConfig::FFMPEG
)

