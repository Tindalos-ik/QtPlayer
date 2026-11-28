#pragma once

#include <memory>

extern "C" {
#include <libavformat/avformat.h>
#include <libavcodec/avcodec.h>
#include <libavutil/frame.h>
}

namespace ffmpeg{

/*
FFmpeg 的资源必须通过对应的 FFmpeg API 进行释放，
所以如果我们想要使用 C++ 的智能指针来管理 FFmpeg 的资源，就需要自定义删除器。
*/

// 输入封装格式上下文删除器
struct FormatContextDeleter{
    // noexcept 表示，该函数不会抛出异常
    void operator()(AVFormatContext* ctx) const noexcept{
        avformat_close_input(&ctx);
    }
};

// 编解码器上下文删除器
struct CodecContextDeleter{
    void operator()(AVCodecContext* ctx) const noexcept{
        avcodec_free_context(&ctx);
    }
};

// 压缩数据包删除器
struct PacketDeleter{
    void operator()(AVPacket* packet) const noexcept{
        av_packet_free(&packet);
    }
};

// 原始音视频帧删除器
struct FrameDeleter{
    void operator()(AVFrame* frame) const noexcept{
        av_frame_free(&frame);
    }
};

// 智能指针类型
using FormatContextPtr = 
    std::unique_ptr<AVFormatContext, ffmpeg::FormatContextDeleter>;

using CodecContextPtr =
    std::unique_ptr<AVCodecContext, ffmpeg::CodecContextDeleter>;

using PacketPtr =
    std::unique_ptr<AVPacket, ffmpeg::PacketDeleter>;

using FramePtr =
    std::unique_ptr<AVFrame, ffmpeg::FrameDeleter>;

// 工厂函数，用于创建智能指针
inline PacketPtr makePacket(){
    return PacketPtr(av_packet_alloc());
}

inline FramePtr makeFrame(){
    return FramePtr(av_frame_alloc());
}

inline CodecContextPtr makeCodecContext(const AVCodec* codec){
    return CodecContextPtr(avcodec_alloc_context3(codec));
}

} // namespace ffmpeg