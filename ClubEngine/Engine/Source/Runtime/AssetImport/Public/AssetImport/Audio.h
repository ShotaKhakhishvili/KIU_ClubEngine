#pragma once

#include <cstdint>
#include <filesystem>
#include <vector>

namespace CE_MA
{

struct FAudioData
{
    std::vector<float> Samples;     // interleaved f32, empty for ProbeAudio
    uint64_t FrameCount = 0;
    uint32_t Channels = 0;
    uint32_t SampleRate = 0;

    bool IsValid() const { return FrameCount > 0 && Channels > 0 && SampleRate > 0; }
};

FAudioData LoadAudio(const std::filesystem::path& path);
FAudioData ProbeAudio(const std::filesystem::path& path);

}