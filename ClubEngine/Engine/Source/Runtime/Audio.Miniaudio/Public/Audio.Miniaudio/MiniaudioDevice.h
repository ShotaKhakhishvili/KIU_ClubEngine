#pragma once

#include <AudioCore/IAudioDevice.h>

#include <memory>
#include <unordered_map>

struct ma_engine;

namespace CE::Audio
{

class MASound;
class MAVoice;

class MiniaudioDevice final : public IAudioDevice
{
public:
    MiniaudioDevice();
    ~MiniaudioDevice() override;

    bool                Init                    (const FDeviceDesc& desc) override;
    void                Shutdown                () override;

    SoundHandle         CreateSound             (const FSoundDesc& desc, const void* pcmData) override;
    SoundHandle         CreateStreamingSound    (const FSoundDesc& desc, const std::filesystem::path& path) override;
    void                DestroySound            (SoundHandle handle) override;

    VoiceHandle         CreateVoice             (SoundHandle sound) override;
    void                DestroyVoice            (VoiceHandle handle) override;

    void                StartVoice              (VoiceHandle handle) override;
    void                StopVoice               (VoiceHandle handle) override;
    bool                IsVoicePlaying          (VoiceHandle handle) const override;

    void                SetVoiceVolume          (VoiceHandle handle, float volume) override;
    void                SetVoicePitch           (VoiceHandle handle, float pitch) override;
    void                SetVoicePan             (VoiceHandle handle, float pan) override;
    void                SetVoiceLooping         (VoiceHandle handle, bool loop) override;

    void                SetMasterVolume         (float volume) override;

private:
    MAVoice* FindVoice(VoiceHandle handle) const;

    std::unique_ptr<ma_engine>  engine;
    uint32                      maxVoices = 64;

    uint32                      nextSoundHandle = 1;
    uint32                      nextVoiceHandle = 1;

    std::unordered_map<uint32, std::unique_ptr<MASound>> sounds;
    std::unordered_map<uint32, std::unique_ptr<MAVoice>> voices;
};

}