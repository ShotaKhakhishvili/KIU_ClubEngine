#pragma once

#include <Core/Types/AudioTypes.h>
#include <Core/Containers/TArray.h>

#include <Audio/FAudioListener.h>
#include <Audio/Scene/FAudioSourceProxy.h>

namespace CE
{

class FAudioScene;
class AudioMixer
{
public:
    AudioMixer(Audio::FBackend backend, const Audio::FDeviceDesc& deviceDesc);
    ~AudioMixer();

    void Update(FAudioScene& scene, const FAudioListener& listener);

    void SetBackend(Audio::FBackend newBackend);

private:
    void SyncVoice(FAudioSourceProxy& proxy, const FAudioListener& listener);
    void ReleaseVoice(FAudioSourceProxy& proxy);

    static void ComputePanGain(const FAudioSourceProxy& proxy, const FAudioListener& listener, float& outPan, float& outGain);

    Audio::FBackend backend;
    Audio::FDeviceDesc deviceDesc;

    // Collected during Update, handled after the pool loop (removing while iterating reorders the pool)
    TArray<FAudioSourceProxyHandle> finishedSources;
};

}