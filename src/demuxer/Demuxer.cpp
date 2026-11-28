#include "Demuxer.h"
#include "utils/FFmpegUtils.h"
#include <cmath>

bool Demuxer::open(const std::string &url)
{
    // 关闭之前的媒体
    close();

    AVFormatContext *formatContext = nullptr;

    // 打开媒体
    int ret = avformat_open_input(
        &formatContext, // 传入的是二级指针，而 unique_ptr 不能直接作为二级指针传入，所以刚开始用裸指针
        url.c_str(),
        nullptr,
        nullptr
    );

    if (ret < 0) {
        setError("Failed to open media", ret);
        return false;
    }

    // 交给智能指针管理
    ffmpeg::FormatContextPtr context(formatContext);

    // 探测媒体流
    ret = avformat_find_stream_info(
        context.get(), 
        nullptr
    );

    if (ret < 0) {
        setError("Failed to find stream info", ret);
        return false;
    }

    // 查找视频流
    int videoIndex = av_find_best_stream(
        context.get(),
        AVMEDIA_TYPE_VIDEO,
        -1, -1, nullptr, 0
    );

    // 查找音频流
    int audioIndex = av_find_best_stream(
        context.get(),
        AVMEDIA_TYPE_AUDIO,
        -1, -1, nullptr, 0
    );

    if(videoIndex < 0 && audioIndex < 0) {
        setError("Failed to find video or audio stream", ret);
        return false;
    }

    // 保存上下文与媒体流索引
    _formatContext = std::move(context);
    _videoStreamIndex = videoIndex >= 0 ? videoIndex : -1;
    _audioStreamIndex = audioIndex >= 0 ? audioIndex : -1;

    // 提取媒体信息
    extractMediaInfo(url);

    return true;
}

// 关闭媒体
bool Demuxer::close()
{
    _formatContext.reset(); // 自动执行自定义删除器
    _videoStreamIndex = -1;
    _audioStreamIndex = -1;
    _mediaInfo = MediaInfo();
    _lastError.clear();
    return true;
}

bool Demuxer::isOpen() const
{
    return _formatContext != nullptr;
}

// 读取压缩数据包
// 调用者持有 PacketPtr
int Demuxer::readPacket(AVPacket *packet)
{
    if(!_formatContext || !packet) {
        return AVERROR(EINVAL);
    }

    // 清楚调用者之前持有的数据引用
    av_packet_unref(packet);

    int ret = av_read_frame(
        _formatContext.get(), 
        packet
    );

    if(ret < 0 && ret != AVERROR_EOF && ret != AVERROR(EAGAIN)) {
        setError("Failed to read packet", ret);
    }

    return ret;
}

// 媒体定位
bool Demuxer::seek(double seconds)
{
    if(!_formatContext) {
        _lastError = "Format context is null";
        return false;
    }

    if(!std::isfinite(seconds) || seconds < 0.0) {
        _lastError = "Invalid seek time";
        return false;
    }

    if(_mediaInfo.duration >= 0.0 && seconds > _mediaInfo.duration) {
        _lastError = "Seek time exceeds media duration";
        return false;
    }

    // 秒转换为 AV_TIME_BASE 单位
    int64_t target = ffmpeg::secondsToTimestamp(seconds, AVRational(AV_TIME_BASE_Q));

    if(target == AV_NOPTS_VALUE) {
        _lastError = "Failed to convert seek time to timestamp";
        return false;
    }

    // 将相对播放时间转换为媒体时间轴时间
    if(_formatContext->start_time != AV_NOPTS_VALUE) {
        int64_t start = _formatContext->start_time;

        if(start > 0 && target > INT64_MAX - start){
            _lastError = "Seek time exceeds maximum value";
            return false;
        }

        target += start;
    }

    int ret = av_seek_frame(
        _formatContext.get(),
        -1,
        target,
        AVSEEK_FLAG_BACKWARD
    );

    if(ret < 0) {
        setError("Failed to seek media", ret);
        return false;
    }

    _lastError.clear();
    return true;
}

int Demuxer::videoStreamIndex() const
{
    return _videoStreamIndex;
}

int Demuxer::audioStreamIndex() const
{
    return _audioStreamIndex;
}

const AVStream *Demuxer::videoStream() const
{
    if(!_formatContext || _videoStreamIndex < 0) {
        return nullptr;
    }

    return _formatContext->streams[_videoStreamIndex];
}

const AVStream *Demuxer::audioStream() const
{
    if(!_formatContext || _audioStreamIndex < 0) {
        return nullptr;
    }

    return _formatContext->streams[_audioStreamIndex];
}

MediaInfo Demuxer::mediaInfo() const
{
    return _mediaInfo;
}

const std::string &Demuxer::lastError() const
{
    return _lastError;
}

// 提取媒体信息
void Demuxer::extractMediaInfo(const std::string &url)
{
    _mediaInfo = MediaInfo();
    _mediaInfo.url = url;

    const auto ctx = _formatContext.get();

    // 封装格式
    if(ctx->iformat && ctx->iformat->name) {
        _mediaInfo.formatName = ctx->iformat->name;
    }

    // 媒体时长
    if(ctx->duration != AV_NOPTS_VALUE) {
        _mediaInfo.duration = 
            static_cast<double>(ctx->duration) / AV_TIME_BASE;
    }

    _mediaInfo.bitRate = ctx->bit_rate;

    // 视频信息
    if(const  AVStream *stream = this->videoStream()) {
        // 编码格式
        const AVCodecParameters *codecParams = stream->codecpar;

        _mediaInfo.hasVideo = true;
        _mediaInfo.width = codecParams->width;
        _mediaInfo.height = codecParams->height;

        if(stream->avg_frame_rate.den && stream->avg_frame_rate.num) {
            _mediaInfo.frameRate = av_q2d(stream->avg_frame_rate);
        }

        _mediaInfo.videoCodec = avcodec_get_name(codecParams->codec_id);
    }

    // 音频信息
    if(const AVStream *stream = this->audioStream()) {
        // 编码格式
        const AVCodecParameters *codecParams = stream->codecpar;

        _mediaInfo.hasAudio = true;
        _mediaInfo.channels = codecParams->ch_layout.nb_channels;
        _mediaInfo.sampleRate = codecParams->sample_rate;

        _mediaInfo.audioCodec = avcodec_get_name(codecParams->codec_id);
    }

}

void Demuxer::setError(const std::string message, int error)
{
    _lastError = message + ": " + ffmpeg::errorToString(error);
}
