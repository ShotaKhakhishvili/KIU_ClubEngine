#include <Core/ClubCore.h>

#include <Audio.Miniaudio/MiniaudioDevice.h>
#include <Audio.Miniaudio/MASound.h>
#include <Audio.Miniaudio/MAVoice.h>

#include <miniaudio.h>

namespace CE::Audio
{

MiniaudioDevice::MiniaudioDevice() = default;

MiniaudioDevice::~MiniaudioDevice()
{
    Shutdown();
}

// ------------ Lifetime ------------

bool MiniaudioDevice::Init(const FDeviceDesc& desc)
{
    if (engine)
        return true;

    auto newEngine = std::make_unique<ma_engine>();
    const ma_engine_config config = ma_engine_config_init();

    if (const ma_result result = ma_engine_init(&config, newEngine.get()); result != MA_SUCCESS)
    {
        CE_LOG(Error, "Failed To Init Audio Engine ({})", ma_result_description(result));
        return false;
    }

    engine = std::move(newEngine);
    maxVoices = desc.maxVoices;

    SetMasterVolume(desc.masterVolume);
    return true;
}

void MiniaudioDevice::Shutdown()
{
    if (!engine)
        return;

    voices.clear();     // voices first: they reference sounds and the engine
    sounds.clear();

    ma_engine_uninit(engine.get());
    engine.reset();
}

// ------------ Sounds ------------

SoundHandle MiniaudioDevice::CreateSound(const FSoundDesc& desc, const void* pcmData)
{
    if (!engine || pcmData == nullptr || desc.channels == 0 || desc.frameCount == 0)
        return {};

    auto sound = std::make_unique<MASound>(desc, pcmData);
    if (sound->GetData() == nullptr)
        return {};

    const uint32 id = nextSoundHandle++;
    sounds.emplace(id, std::move(sound));

    return SoundHandle{ id };
}

SoundHandle MiniaudioDevice::CreateStreamingSound(const FSoundDesc& desc, const std::filesystem::path& path)
{
    if (!engine || path.empty())
        return {};

    const uint32 id = nextSoundHandle++;
    sounds.emplace(id, std::make_unique<MASound>(desc, path));

    return SoundHandle{ id };
}

void MiniaudioDevice::DestroySound(const SoundHandle handle)
{
    // Voices read the sound's PCM directly, so they go first
    std::erase_if(voices, [&](const auto& pair) { return pair.second->GetSoundId() == handle.id; });

    sounds.erase(handle.id);
}

// ------------ Voices ------------

VoiceHandle MiniaudioDevice::CreateVoice(const SoundHandle sound)
{
    const auto soundIt = sounds.find(sound.id);

    if (!engine || soundIt == sounds.end())
        return {};

    if (voices.size() >= maxVoices)
    {
        CE_LOG(Warning, "Audio Voice Limit Reached ({})", maxVoices);
        return {};
    }

    auto voice = std::make_unique<MAVoice>(*engine, *soundIt->second, sound.id);
    if (!voice->IsValid())
        return {};

    const uint32 id = nextVoiceHandle++;
    voices.emplace(id, std::move(voice));

    return VoiceHandle{ id };
}

void MiniaudioDevice::DestroyVoice(const VoiceHandle handle)
{
    voices.erase(handle.id);
}

void MiniaudioDevice::StartVoice(const VoiceHandle handle)
{
    if (MAVoice* voice = FindVoice(handle))
        voice->Start();
}

void MiniaudioDevice::StopVoice(const VoiceHandle handle)
{
    if (MAVoice* voice = FindVoice(handle))
        voice->Stop();
}

bool MiniaudioDevice::IsVoicePlaying(const VoiceHandle handle) const
{
    const MAVoice* voice = FindVoice(handle);
    return voice && voice->IsPlaying();
}

// ------------ Voice Parameters ------------

void MiniaudioDevice::SetVoiceVolume(const VoiceHandle handle, const float volume)
{
    if (MAVoice* voice = FindVoice(handle))
        voice->SetVolume(volume);
}

void MiniaudioDevice::SetVoicePitch(const VoiceHandle handle, const float pitch)
{
    if (MAVoice* voice = FindVoice(handle))
        voice->SetPitch(pitch);
}

void MiniaudioDevice::SetVoicePan(const VoiceHandle handle, const float pan)
{
    if (MAVoice* voice = FindVoice(handle))
        voice->SetPan(pan);
}

void MiniaudioDevice::SetVoiceLooping(const VoiceHandle handle, const bool loop)
{
    if (MAVoice* voice = FindVoice(handle))
        voice->SetLooping(loop);
}

// ------------ Global ------------

void MiniaudioDevice::SetMasterVolume(const float volume)
{
    if (engine)
        ma_engine_set_volume(engine.get(), volume);
}

// ------------ Helpers ------------

MAVoice* MiniaudioDevice::FindVoice(const VoiceHandle handle) const
{
    const auto it = voices.find(handle.id);
    return it != voices.end() ? it->second.get() : nullptr;
}

}