#pragma once

#include <Core/Types/AudioTypes.h>

#include <Audio/AudioMixer.h>
#include <Audio/FAudioListener.h>

#include <Engine/ISystem.h>

#include <memory>

namespace CE
{

class WorldSystem;
class UWorld;

class AudioSystem final : public ISystem
{
public:
    AudioSystem(WorldSystem* worldSystem, Audio::FBackend backend = Audio::FBackend::Miniaudio);

    const char*                     GetName         () const noexcept   override;

    bool                            Init            ()                  override;
    void                            Shutdown        ()                  override;
    int                             Update          (float dt)          override;

    void                            SetBackend      (Audio::FBackend backend);

private:
    FAudioListener                  BuildListener   (const UWorld& world) const;

    std::unique_ptr<AudioMixer>     mixer;
    WorldSystem*                    worldSystem;
    Audio::FBackend                 backend;
    Audio::FDeviceDesc              deviceDesc;
};

}