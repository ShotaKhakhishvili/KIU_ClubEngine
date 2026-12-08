#pragma once

#include <Core/Containers/TPool.h>

#include <CoreUObject/TObjectHandle.h>

#include <AudioCore/AudioHandle.h>

#include <Asset/USound.h>

#include <Audio/FSoundSettings.h>

namespace CE
{

struct FAudioSourceProxy;
using FAudioSourceProxyHandle = TPoolHandle<FAudioSourceProxy>;

struct FAudioSourceProxy
{
    TObjectHandle<USound>       sound;
    FSoundSettings              settings;
    FTransform                  localToWorld    = {};
    bool                        autoDestroy     = false;
    FAudioSourceProxyHandle     selfHandle      = FAudioSourceProxyHandle();
    Audio::VoiceHandle          voiceHandle     = Audio::VoiceHandle();
    uint32                      playRequest     = 0;
    uint32                      voiceRequest    = 0;
    bool                        voiceStarted    = false;
};

}