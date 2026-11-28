# 这个文件会查找 FFmpeg 的头文件和链接库，并创建一个统一的 CMake Target FFmpeg::FFmpeg
find_path(
    FFmpeg_INCLUDE_DIR
    NAMES libavformat/avformat.h
    HINTS "${FFMPEG_ROOT}"
    PATH_SUFFIXES include
)

find_library(
    FFmpeg_AVFORMAT_LIBRARY
    NAMES avformat
    HINTS "${FFMPEG_ROOT}"
    PATH_SUFFIXES lib
)

find_library(
    FFmpeg_AVCODEC_LIBRARY
    NAMES avcodec
    HINTS "${FFMPEG_ROOT}"
    PATH_SUFFIXES lib
)

find_library(
    FFmpeg_AVUTIL_LIBRARY
    NAMES avutil
    HINTS "${FFMPEG_ROOT}"
    PATH_SUFFIXES lib
)

include(FindPackageHandleStandardArgs)

find_package_handle_standard_args(
    FFmpeg
    REQUIRED_VARS
        FFmpeg_INCLUDE_DIR
        FFmpeg_AVFORMAT_LIBRARY
        FFmpeg_AVCODEC_LIBRARY
        FFmpeg_AVUTIL_LIBRARY
)

if(FFmpeg_FOUND AND NOT TARGET FFmpeg::FFmpeg)

    add_library(FFmpeg::FFmpeg INTERFACE IMPORTED)

    set_target_properties(
        FFmpeg::FFmpeg
        PROPERTIES
        INTERFACE_INCLUDE_DIRECTORIES
            "${FFmpeg_INCLUDE_DIR}"

        INTERFACE_LINK_LIBRARIES
            "${FFmpeg_AVFORMAT_LIBRARY};${FFmpeg_AVCODEC_LIBRARY};${FFmpeg_AVUTIL_LIBRARY}"
    )

endif()