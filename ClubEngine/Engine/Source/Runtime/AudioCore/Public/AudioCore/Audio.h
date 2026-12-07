#pragma once

#include <AudioCore/IAudioDevice.h>

namespace CE::Audio
{

    IAudioDevice& Get();
    void Set(std::unique_ptr<IAudioDevice> newAudioDevice);

}