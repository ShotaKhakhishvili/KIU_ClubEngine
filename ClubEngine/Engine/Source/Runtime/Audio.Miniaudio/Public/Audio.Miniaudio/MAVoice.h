#pragma once

#include <Core/Types/CoreTypes.h>

#include <memory>

struct ma_engine;

namespace CE::Audio
{

class MASound;

class MAVoice
{
public:
    MAVoice(ma_engine& engine, const MASound& sound, uint32 soundId);
    ~MAVoice();

    MAVoice(const MAVoice&) = delete;
    MAVoice& operator=(const MAVoice&) = delete;

    bool IsValid() const;
    uint32 GetSoundId() const;

    void Start();
    void Stop();
    bool IsPlaying() const;

    void SetVolume(float volume);
    void SetPitch(float pitch);
    void SetPan(float pan);
    void SetLooping(bool loop);

private:
    struct FMaState;
    std::unique_ptr<FMaState>   state;
    uint32                      soundId = 0;

};

}