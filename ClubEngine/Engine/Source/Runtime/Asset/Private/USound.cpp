#include <Core/ClubCore.h>

#include <AudioCore/Audio.h>
#include <AudioCore/IAudioDevice.h>

#include <Asset/USound.h>

#include <AssetImport/Audio.h>

#include <cstdint>

namespace CE
{

IMPLEMENT_CLASS(USound)

bool                            USound::IsReady         () const noexcept { return handle.IsValid(); }

Audio::SoundHandle              USound::GetHandle       () const noexcept { return handle; }
const Audio::FSoundDesc&        USound::GetDesc         () const noexcept { return desc; }

const std::filesystem::path&    USound::GetSourcePath   () const noexcept { return sourcePath; }
Audio::ESoundLoadMode           USound::GetLoadMode     () const noexcept { return loadMode; }
bool                            USound::IsStreamed      () const noexcept { return loadMode == Audio::ESoundLoadMode::Streamed; }

uint32_t                        USound::GetChannels     () const noexcept { return desc.channels; }
uint32_t                        USound::GetSampleRate   () const noexcept { return desc.sampleRate; }
uint64_t                        USound::GetFrameCount   () const noexcept { return desc.frameCount; }
bool                            USound::IsMono          () const noexcept { return desc.channels == 1; }
bool                            USound::IsStereo        () const noexcept { return desc.channels == 2; }

USound::~USound()
{
    Release();
}

bool USound::BuildFromSourceFile(const std::filesystem::path& path, const Audio::ESoundLoadMode mode)
{
    Release();

    const bool streamed = mode == Audio::ESoundLoadMode::Streamed;

    const CE_MA::FAudioData data = streamed
        ? CE_MA::ProbeAudio(path)
        : CE_MA::LoadAudio(path);

    if (!data.IsValid())
    {
        CE_LOG(Error, "Failed To Load Sound File: [{}]", path.string());
        return false;
    }

    Audio::FSoundDesc newDesc;
    newDesc.format = Audio::FSampleFormat::F32;
    newDesc.channels = data.Channels;
    newDesc.sampleRate = data.SampleRate;
    newDesc.frameCount = data.FrameCount;

    handle = streamed
        ? Audio::Get().CreateStreamingSound(newDesc, path)
        : Audio::Get().CreateSound(newDesc, data.Samples.data());

    if (!handle.IsValid())
    {
        CE_LOG(Error, "Failed To Create Sound: [{}]", path.string());
        return false;
    }

    desc = newDesc;
    sourcePath = path;
    loadMode = mode;
    return true;
}

void USound::Release()
{
    if(!handle.IsValid())
        return;

    Audio::Get().DestroySound(handle);
    handle.Invalidate();
}

float USound::GetDuration() const noexcept
{
    if(desc.sampleRate == 0)
        return 0.0f;

    return static_cast<float>(static_cast<double>(desc.frameCount) / desc.sampleRate);
}

uint64 USound::GetMemorySize() const noexcept
{
    if(IsStreamed())
        return 0;

    const uint64 bytesPerSample = desc.format == Audio::FSampleFormat::S16 ? 2 : 4;
    return desc.frameCount * desc.channels * bytesPerSample;
}

}