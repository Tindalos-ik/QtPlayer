cmake_minimum_required(VERSION 3.21)
project(QtPlayer LANGUAGES CXX)

# 使用项目内的 FindFFmpeg.cmake
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
find_package(FFmpeg REQUIRED)

add_executable(QtPlayer
    src/main.cpp
    src/core/MediaInfo.h
    src/demuxer/Demuxer.cpp
    src/demuxer/Demuxer.h
    src/utils/FFmpegTypes.h
    src/utils/FFmpegUtils.cpp
    src/utils/FFmpegUtils.h
)
set_target_properties(QtPlayer PROPERTIES CXX_EXTENSIONS OFF)
target_compile_features(QtPlayer PRIVATE cxx_std_17)
target_include_directories(QtPlayer PRIVATE src)
target_link_libraries(QtPlayer PRIVATE FFmpeg::FFmpeg)