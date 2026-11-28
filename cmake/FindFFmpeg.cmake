# FFmpeg_ROOT 是包含 include/ 和 lib/ 的开发包根目录。
# find_package 会自动把它加入 find_path 和 find_library 的搜索路径。
find_path(FFmpeg_INCLUDE_DIR NAMES libavutil/avutil.h)

# 依赖其他库的组件排在前面，供按从左到右顺序解析的静态链接器使用。
set(_FFmpeg_components avformat avcodec swresample swscale avutil)
set(_FFmpeg_required_vars FFmpeg_INCLUDE_DIR)
set(_FFmpeg_libraries)
foreach(_FFmpeg_component IN LISTS _FFmpeg_components)
    find_library(FFmpeg_${_FFmpeg_component}_LIBRARY NAMES ${_FFmpeg_component})
    list(APPEND _FFmpeg_required_vars FFmpeg_${_FFmpeg_component}_LIBRARY)
    list(APPEND _FFmpeg_libraries "${FFmpeg_${_FFmpeg_component}_LIBRARY}")
endforeach()

# 按 find_package 的 REQUIRED / QUIET 选项处理缺失的头文件和库。
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(FFmpeg REQUIRED_VARS ${_FFmpeg_required_vars})
mark_as_advanced(${_FFmpeg_required_vars})

# 通过同一个目标传递头文件路径和链接库，调用方只需链接 FFmpeg::FFmpeg。
if(FFmpeg_FOUND AND NOT TARGET FFmpeg::FFmpeg)
    add_library(FFmpeg::FFmpeg INTERFACE IMPORTED)
    set_target_properties(FFmpeg::FFmpeg PROPERTIES
        INTERFACE_INCLUDE_DIRECTORIES "${FFmpeg_INCLUDE_DIR}"
        INTERFACE_LINK_LIBRARIES "${_FFmpeg_libraries}"
    )
endif()

unset(_FFmpeg_component)
unset(_FFmpeg_components)
unset(_FFmpeg_required_vars)
unset(_FFmpeg_libraries)
