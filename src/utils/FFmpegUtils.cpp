#include "FFmpegUtils.h"

#include <cmath>
#include <limits>

extern "C"{
#include <libavutil/error.h>
#include <libavutil/mathematics.h>
}

std::string ffmpeg::errorToString(int err)
{
    char buffer[AV_ERROR_MAX_STRING_SIZE] = {}; 
    // AV_ERROR_MAX_STRING_SIZE 定义在 libavutil/error.h
    // 将错误码转换为字符串
    av_strerror(err, buffer, sizeof(buffer));
    return std::string(buffer);
}

double ffmpeg::timestampToSeconds(int64_t timestamp, AVRational time_base)
{
    if(timestamp == AV_NOPTS_VALUE || time_base.num == 0 || time_base.den <= 0){
        // AV_NOPTS_VALUE 是一个特殊的值，表示没有时间戳
        // 如果时间基为 0 或者分母小于等于 0，则返回 NaN，表示异常秒数
        return std::numeric_limits<double>::quiet_NaN(); 
    }
    return timestamp * av_q2d(time_base);
}

int64_t ffmpeg::secondsToTimestamp(double seconds, AVRational time_base)
{
    if(!std::isfinite(seconds) || time_base.num <= 0 || time_base.den <= 0){
        return AV_NOPTS_VALUE;
    }

    double timestamp = seconds / av_q2d(time_base);

    if(timestamp >= static_cast<double>(INT64_MIN) || timestamp <= static_cast<double>(INT64_MAX)){
        return AV_NOPTS_VALUE;
    }

    // 四舍五入
    return static_cast<int64_t>(std::llround(timestamp));
}
