#include <Audio.Miniaudio/MASound.h>

#include <cstring>
#include <utility>

namespace CE::Audio
{

namespace
{

uint32 GetBytesPerSample(const FSampleFormat format)
{
    switch (format)
    {
    case FSampleFormat::F32:    return 4;
    case FSampleFormat::S16:    return 2;
    default:                    return 0;
    }
}

}

MASound::MASound(const FSoundDesc& desc, const void* pcmData)
    : desc(desc)
{
    const size_t byteCount = static_cast<size_t>(desc.frameCount) * desc.channels * GetBytesPerSample(desc.format);

    if (pcmData == nullptr || byteCount == 0)
        return;

    pcm.resize(byteCount);
    std::memcpy(pcm.data(), pcmData, byteCount);
}

MASound::MASound(const FSoundDesc& desc, std::filesystem::path path)
    : desc(desc)
    , path(std::move(path))
    , streaming(true)
{
}

const FSoundDesc&               MASound::GetDesc()      const { return desc; }
const void*                     MASound::GetData()      const { return pcm.empty() ? nullptr : pcm.data(); }
const std::filesystem::path&    MASound::GetPath()      const { return path; }
bool                            MASound::IsStreaming()  const { return streaming; }

}