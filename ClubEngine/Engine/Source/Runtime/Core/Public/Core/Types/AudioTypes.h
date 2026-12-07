#pragma once

#include <Core/Types/CoreTypes.h>

namespace CE::Audio
{

enum class FBackend
{
    Miniaudio,
    Null,
    Count
};

enum class FSampleFormat
{
    F32,
    S16,
    Count
};

struct FDeviceDesc
{
    float   masterVolume    = 1.0f;
    uint32  maxVoices       = 64;
};

struct FSoundDesc
{
    FSampleFormat    format      = FSampleFormat::F32;
    uint32          channels    = 0;
    uint32          sampleRate  = 0;
    uint64          frameCount  = 0;
};

}