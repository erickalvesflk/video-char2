cmake_minimum_required(VERSION 3.31)

project(videochar-2 VERSION 0.1 LANGUAGES C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED) # ajuda a encontrar bibliotecas baixadas no sistema

pkg_check_modules(FFMPEG REQUIRED IMPORTED_TARGET # cria target do FFMPEG
    libavformat
    libavcodec
    libavutil
    libswscale
)

add_library(handlers STATIC
    src/imgHandler.c
    src/videoHandler.c
    src/charCreator.c
    src/exeGenerator.c
)

target_include_directories(handlers PUBLIC
    ${PROJECT_SOURCE_DIR}/include
)

add_executable(videochar # target princial
src/main.c
)

target_include_directories(videochar PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(videochar PRIVATE PkgConfig::FFMPEG)
target_link_libraries(videochar PRIVATE handlers)


file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/assets")
file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/assets/img")
file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/assets/video")