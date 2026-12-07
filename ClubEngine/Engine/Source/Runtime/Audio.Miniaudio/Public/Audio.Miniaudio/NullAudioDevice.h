#pragma once

#include <AudioCore/IAudioDevice.h>

namespace CE::Audio
{

// Accepts every call and plays nothing. Used for offline renders, tests and machines with no audio output.
class NullAudioDevice final : public IAudioDevice
{
public:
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
    uint32 nextSoundHandle = 1;
    uint32 nextVoiceHandle = 1;
};

}