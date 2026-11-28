/*
Demuxer 负责
* 打开和关闭媒体输入
* 探测媒体流
* 选择音视频流
* 提取媒体信息
* 读取压缩数据包
* 媒体定位
*/

#pragma once

#include <string>

#include "core/MediaInfo.h"
#include "utils/FFmpegTypes.h"

class Demuxer {
public:
    Demuxer() = default;
    ~Demuxer() = default;

    // 禁止拷贝
    Demuxer(const Demuxer&) = delete;
    Demuxer& operator=(const Demuxer&) = delete;

    // 打开与关闭媒体
    bool open(const std::string& url);
    bool close();

    bool isOpen() const;

    // 读取压缩数据包，返回数字，从而调用者可以区分不同的返回状态
    int readPacket(AVPacket* packet);

    // 跳转到指定播放时间
    bool seek(double seconds);

    // 获取媒体流索引
    int videoStreamIndex() const;
    int audioStreamIndex() const;

    // 获取媒体流
    const AVStream* videoStream() const;
    const AVStream* audioStream() const;

    // 获取媒体信息
    MediaInfo mediaInfo() const;

    // 获取最近一次错误
    const std::string& lastError() const;

private:
    void extractMediaInfo(const std::string& url);

    void setError(const std::string message, int error);
    
private:
    ffmpeg::FormatContextPtr _formatContext;

    int _videoStreamIndex = -1;
    int _audioStreamIndex = -1;

    MediaInfo _mediaInfo;

    std::string _lastError;
};