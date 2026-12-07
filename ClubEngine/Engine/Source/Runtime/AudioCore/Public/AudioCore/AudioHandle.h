#pragma once

#include <Core/Types/THandle.h>

namespace CE::Audio
{
    template<typename T>
    using AudioHandle = THandle<T>;

    class AudioSoundTag{};
    class AudioVoiceTag{};

    using SoundHandle = AudioHandle<AudioSoundTag>;
    using VoiceHandle = AudioHandle<AudioVoiceTag>;
}