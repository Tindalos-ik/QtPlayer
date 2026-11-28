/*
将 UI 与 AVFormatContext 分离，将需要的媒体信息保存成独立的值对象
*/

#pragma once

#include <string>
#include <cstdint>

struct MediaInfo{
    std::string url;
    std::string formatName;

    // 媒体整体信息
    double duration = -1.0;
    int64_t bitRate = 0;

    // 视频信息
    bool hasVideo = false;

    int width = 0;
    int height = 0;
    double frameRate = 0.0;

    std::string videoCodec; // 视频编码格式

    // 音频信息
    bool hasAudio = false;

    int sampleRate = 0;
    int channels = 0;

    std::string audioCodec; // 音频编码格式
};