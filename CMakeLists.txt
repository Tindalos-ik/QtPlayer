cmake_minimum_required(VERSION 3.20)

project(QtPlayer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# FFmpeg 安装路径
set(
    FFMPEG_ROOT
    "D:/SDK/ffmpeg"
    CACHE PATH
    "FFmpeg installation directory"
)

# 添加自定义 CMake 模块目录
list(APPEND CMAKE_MODULE_PATH
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake"
)

find_package(FFmpeg REQUIRED)

# 播放器核心库
add_library(PlayerCore STATIC
    src/core/MediaInfo.h

    src/utils/FFmpegTypes.h
    src/utils/FFmpegUtils.h
    src/utils/FFmpegUtils.cpp

    src/demuxer/Demuxer.h
    src/demuxer/Demuxer.cpp
)

target_include_directories(
    PlayerCore PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_link_libraries(
    PlayerCore PUBLIC
    FFmpeg::FFmpeg
)

# 测试程序
add_executable(QtPlayer
    src/main.cpp
)

target_link_libraries(
    QtPlayer PRIVATE
    PlayerCore
)