cmake_minimum_required(VERSION 3.31)

project(VideoChar VERSION 1.0 LANGUAGES C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED) # ajuda a encontrar bibliotecas baixadas no sistema

pkg_check_modules(FFMPEG REQUIRED IMPORTED_TARGET # cria target do FFMPEG
    libavformat
    libavcodec
    libavutil
)

add_executable(VideoChar # target princial
    src/main.cpp
)

target_link_libraries(VideoChar PRIVATE
    PkgConfig::FFMPEG
)

