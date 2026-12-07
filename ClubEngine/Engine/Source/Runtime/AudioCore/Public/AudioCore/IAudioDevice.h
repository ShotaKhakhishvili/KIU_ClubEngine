#pragma once

#include <Core/ClubCore.h>
#include <Core/Types/AudioTypes.h>

#include <AudioCore/AudioHandle.h>

#include <filesystem>
#include <memory>

namespace CE::Audio
{

class IAudioDevice
{
public:
    virtual ~IAudioDevice() = default;

    // ------------ Lifetime ------------

    virtual bool                Init                    (const FDeviceDesc& desc) = 0;
    virtual void                Shutdown                () = 0;

    // ------------ Sounds ------------

    // Copies the PCM data, the caller can free its buffer afterward
    virtual SoundHandle         CreateSound(
        const FSoundDesc& desc,
        const void* pcmData
    ) = 0;

    // Keeps only the path, the data is read from disk while playing
    virtual SoundHandle         CreateStreamingSound(
        const FSoundDesc& desc,
        const std::filesystem::path& path
    ) = 0;

    virtual void                DestroySound            (SoundHandle handle) = 0;

    // ------------ Voices ------------

    virtual VoiceHandle         CreateVoice             (SoundHandle sound) = 0;
    virtual void                DestroyVoice            (VoiceHandle handle) = 0;

    virtual void                StartVoice              (VoiceHandle handle) = 0;
    virtual void                StopVoice               (VoiceHandle handle) = 0;
    virtual bool                IsVoicePlaying          (VoiceHandle handle) const = 0;

    // ------------ Voice Parameters ------------

    virtual void                SetVoiceVolume          (VoiceHandle handle, float volume) = 0;
    virtual void                SetVoicePitch           (VoiceHandle handle, float pitch) = 0;
    virtual void                SetVoicePan             (VoiceHandle handle, float pan) = 0;    // -1 left, 0 center, 1 right
    virtual void                SetVoiceLooping         (VoiceHandle handle, bool loop) = 0;

    // ------------ Global ------------

    virtual void                SetMasterVolume         (float volume) = 0;
};

IAudioDevice& Get();
void Set(std::unique_ptr<IAudioDevice> newDevice);

}