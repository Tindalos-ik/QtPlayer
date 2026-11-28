#include <iostream>
#include <iomanip>
#include <cmath>

#include "demuxer/Demuxer.h"
#include "utils/FFmpegTypes.h"
#include "utils/FFmpegUtils.h"

void printMediaInfo(const MediaInfo& info) {
    std::cout << "\n===== Media Info =====\n";

    std::cout << "URL: " << info.url << '\n';
    std::cout << "Format: " << info.formatName << '\n';
    std::cout << "Duration: " << info.duration << " s\n";
    std::cout << "Bitrate: " << info.bitRate << " bps\n";

    if (info.hasVideo) {
        std::cout << "\n===== Video =====\n";

        std::cout << "Codec: " << info.videoCodec << '\n';

        std::cout << "Resolution: "
                  << info.width << "x"
                  << info.height << '\n';

        std::cout << "Frame rate: "
                  << info.frameRate << '\n';
    }

    if (info.hasAudio) {
        std::cout << "\n===== Audio =====\n";

        std::cout << "Codec: " << info.audioCodec << '\n';

        std::cout << "Sample rate: "
                  << info.sampleRate << '\n';

        std::cout << "Channels: "
                  << info.channels << '\n';
    }
}

void printTimestamp(
    int64_t timestamp,
    AVRational timeBase
) {
    double seconds = ffmpeg::timestampToSeconds(
        timestamp,
        timeBase
    );

    if (std::isnan(seconds)) {
        std::cout << "N/A";
    }
    else {
        std::cout << seconds << " s";
    }
}

int main(int argc, char* argv[]) {
    const std::string url =
        argc > 1 ? argv[1] : "samples/input.mp4";

    // 1. 创建解封装器
    Demuxer demuxer;

    // 2. 打开媒体
    if (!demuxer.open(url)) {
        std::cerr << demuxer.lastError() << '\n';
        return 1;
    }

    // 3. 输出媒体信息
    printMediaInfo(demuxer.mediaInfo());

    // 4. 创建数据包
    auto packet = ffmpeg::makePacket();

    if (!packet) {
        std::cerr << "分配 AVPacket 失败\n";
        return 1;
    }

    int64_t videoCount = 0;
    int64_t audioCount = 0;

    std::cout << std::fixed << std::setprecision(3);

    std::cout << "\n===== Packets =====\n";

    // 5. 循环读取数据包
    while (true) {
        int ret = demuxer.readPacket(packet.get());

        if (ret == AVERROR_EOF) {
            std::cout << "读取完成\n";
            break;
        }

        if (ret < 0) {
            std::cerr << ffmpeg::errorToString(ret) << '\n';
            return 1;
        }

        const AVStream* stream = nullptr;
        const char* type = nullptr;

        if (packet->stream_index ==
            demuxer.videoStreamIndex()) {

            stream = demuxer.videoStream();
            type = "Video";
            videoCount++;
        }
        else if (packet->stream_index ==
                 demuxer.audioStreamIndex()) {

            stream = demuxer.audioStream();
            type = "Audio";
            audioCount++;
        }
        else {
            continue;
        }

        std::cout << "[" << type << "] "
                  << "size=" << packet->size
                  << ", PTS=";

        printTimestamp(
            packet->pts,
            stream->time_base
        );

        std::cout << ", DTS=";

        printTimestamp(
            packet->dts,
            stream->time_base
        );

        std::cout << '\n';
    }

    std::cout << "\n===== Statistics =====\n";
    std::cout << "Video packets: " << videoCount << '\n';
    std::cout << "Audio packets: " << audioCount << '\n';

    return 0;
}