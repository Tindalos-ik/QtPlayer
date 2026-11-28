/*
这个模块负责封装 FFmpeg 中常用的辅助函数，避免在不同模块中重复编写相同的代码
主要实现
* FFmpeg 错误码转换
* 时间戳转换为秒
* 秒转换为时间戳
*/

#pragma once

#include <string>
#include <cstdint>

extern "C"{
#include <libavutil/avutil.h>
#include <libavutil/rational.h>
}

namespace ffmpeg{

std::string errorToString(int err);

double timestampToSeconds(int64_t timestamp, AVRational time_base);

int64_t secondsToTimestamp(double seconds, AVRational time_base);


}// namespace ffmpeg


