#include <Core/ClubCore.h>

#include <CoreUObject/AssetRegistry.h>

#include <AudioCore/Audio.h>

#include <Audio.Miniaudio/MiniaudioDevice.h>
#include <Audio.Miniaudio/NullAudioDevice.h>

#include <Asset/USound.h>

#include <Audio/AudioMixer.h>
#include <Audio/Scene/FAudioScene.h>

#include <algorithm>

namespace CE
{

AudioMixer::AudioMixer(const Audio::FBackend backend, const Audio::FDeviceDesc& deviceDesc)
    : backend(backend), deviceDesc(deviceDesc)
{
    SetBackend(backend);
}

AudioMixer::~AudioMixer()
{
    Audio::Get().Shutdown();
}

void AudioMixer::SetBackend(const Audio::FBackend newBackend)
{
    backend = newBackend;

    std::unique_ptr<Audio::IAudioDevice> device;

    switch (backend)
    {
        case Audio::FBackend::Miniaudio:
            device = std::make_unique<Audio::MiniaudioDevice>();
            break;

        case Audio::FBackend::Null:
        default:
            device = std::make_unique<Audio::NullAudioDevice>();
            break;
    }

    if (!device->Init(deviceDesc))
    {
        CE_LOG(Warning, "Audio Backend Failed To Init, Falling Back To Null Device");
        device = std::make_unique<Audio::NullAudioDevice>();
        device->Init(deviceDesc);
    }

    Audio::Set(std::move(device));
}

void AudioMixer::Update(FAudioScene& scene, const FAudioListener& listener)
{
    finishedSources.clear();

    scene.ForEachSource([&](FAudioSourceProxy& proxy)
    {
        SyncVoice(proxy, listener);
    });

    // Outside the loop: listeners may remove proxies, and removing reorders the pool
    for (const FAudioSourceProxyHandle& handle : finishedSources)
    {
        const FAudioSourceProxy* proxy = scene.ResolveSource(handle);
        const bool autoDestroy = proxy && proxy->autoDestroy;

        scene.OnSourceFinished.Broadcast(handle);

        if (autoDestroy)
            scene.RemoveSource(handle);
    }
}

void AudioMixer::SyncVoice(FAudioSourceProxy& proxy, const FAudioListener& listener)
{
    Audio::IAudioDevice& device = Audio::Get();

    // Stopped

    if (proxy.playRequest == 0)
    {
        ReleaseVoice(proxy);
        proxy.voiceRequest = 0;
        return;
    }

    // New play request called

    if (proxy.playRequest != proxy.voiceRequest)
    {
        ReleaseVoice(proxy);
        proxy.voiceRequest = proxy.playRequest;

        const USound* sound = Resolve(proxy.sound);

        if (sound == nullptr || !sound->IsReady())
        {
            proxy.playRequest = 0;
            finishedSources.push_back(proxy.selfHandle);
            return;
        }

        proxy.voiceHandle = device.CreateVoice(sound->GetHandle());

        if (!proxy.voiceHandle.IsValid())
        {
            proxy.playRequest = 0;
            finishedSources.push_back(proxy.selfHandle);
            return;
        }
    }

    // Refreshing parameters

    float pan = 0.0f;
    float gain = 1.0f;
    ComputePanGain(proxy, listener, pan, gain);

    device.SetVoiceVolume   (proxy.voiceHandle, proxy.settings.volume * gain);
    device.SetVoicePitch    (proxy.voiceHandle, proxy.settings.pitch);
    device.SetVoicePan      (proxy.voiceHandle, pan);
    device.SetVoiceLooping  (proxy.voiceHandle, proxy.settings.loop);

    // Start/Finish

    if (proxy.voiceRequest == proxy.playRequest && !device.IsVoicePlaying(proxy.voiceHandle))
    {
        if (proxy.settings.loop)
        {
            return; // A real device never stops a looping voice, only the Null device reports it as not playing
        }

        if (proxy.voiceStarted)
        {
            ReleaseVoice(proxy);
            proxy.playRequest = 0;
            finishedSources.push_back(proxy.selfHandle);
            return;
        }

        device.StartVoice(proxy.voiceHandle);
        proxy.voiceStarted = true;
    }
}

void AudioMixer::ReleaseVoice(FAudioSourceProxy& proxy)
{
    if (proxy.voiceHandle.IsValid())
        Audio::Get().DestroyVoice(proxy.voiceHandle);

    proxy.voiceHandle.Invalidate();
    proxy.voiceStarted = false;
    proxy.voiceRequest = 0;
}

void AudioMixer::ComputePanGain(const FAudioSourceProxy& proxy, const FAudioListener& listener, float& outPan, float& outGain)
{
    if (!proxy.settings.spatialize || proxy.settings.maxDistance <= 0.0f)
    {
        outPan  = proxy.settings.pan;
        outGain = 1.0f;
        return;
    }

    const FVector toSource  = proxy.localToWorld.Translation - listener.position;
    const double  distance  = Length(toSource);
    const double  maxDist   = proxy.settings.maxDistance;

    outGain = static_cast<float>(1.0 - std::clamp(distance / maxDist, 0.0, 1.0));
    const FVector dir = distance > 1e-4 ? toSource / distance : FVector{};
    outPan = static_cast<float>(std::clamp(Dot(dir, listener.right), -1.0, 1.0));
}

}