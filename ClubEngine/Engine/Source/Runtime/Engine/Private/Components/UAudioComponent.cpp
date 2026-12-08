#include <Engine/Components/UAudioComponent.h>

#include <Engine/Actors/AActor.h>
#include <Engine/World/UWorld.h>

namespace CE
{
IMPLEMENT_CLASS(UAudioComponent)

TObjectHandle<USound>   UAudioComponent::GetSound()         const { return sound;                   }
const FSoundSettings&   UAudioComponent::GetSettings()      const { return settings;                }
float                   UAudioComponent::GetVolume()        const { return settings.volume;         }
float                   UAudioComponent::GetPitch()         const { return settings.pitch;          }
float                   UAudioComponent::GetPan()           const { return settings.pan;            }
bool                    UAudioComponent::IsLooping()        const { return settings.loop;           }
bool                    UAudioComponent::IsSpatialized()    const { return settings.spatialize;     }
float                   UAudioComponent::GetMaxDistance()   const { return settings.maxDistance;    }
bool                    UAudioComponent::IsAutoPlay()       const { return autoPlay;                }

void UAudioComponent::OnTransformUpdated()
{
    Super::OnTransformUpdated();

    if (IsRegistered())
        GetOwner()->GetWorld()->GetAudioScene().UpdateSourceTransform(proxyHandle, GetWorldTransform());
}

void UAudioComponent::OnRegister()
{
    Super::OnRegister();

    FAudioSourceProxy proxy;
    proxy.localToWorld = GetWorldTransform();
    proxy.settings = settings;
    proxy.sound = sound;
    proxy.autoDestroy = false;

    FAudioScene& scene = GetOwner()->GetWorld()->GetAudioScene();

    proxyHandle = scene.AddSource(proxy);

    finishedBinding = scene.OnSourceFinished.Add(this, &UAudioComponent::HandleSourceFinished);
}

void UAudioComponent::OnUnregister()
{
    FAudioScene& scene = GetOwner()->GetWorld()->GetAudioScene();

    if (proxyHandle.IsValid())
        scene.RemoveSource(proxyHandle);

    scene.OnSourceFinished.Remove(finishedBinding);
    finishedBinding = {};
    proxyHandle = {};

    Super::OnUnregister();
}

void UAudioComponent::BeginPlay()
{
    Super::BeginPlay();

    if (autoPlay)
        Play();
}

void UAudioComponent::SetSound(const TObjectHandle<USound> newSound)
{
    sound = newSound;

    if (IsRegistered())
        GetOwner()->GetWorld()->GetAudioScene().UpdateSourceSound(proxyHandle, sound);
}

void UAudioComponent::SetSettings(const FSoundSettings& newSettings)
{
    settings = newSettings;
    UpdateProxySettings();
}

void UAudioComponent::SetVolume(const float newVolume)
{
    settings.volume = newVolume;
    UpdateProxySettings();
}

void UAudioComponent::SetPitch(const float newPitch)
{
    settings.pitch = newPitch;
    UpdateProxySettings();
}

void UAudioComponent::SetPan(const float newPan)
{
    settings.pan = newPan;
    UpdateProxySettings();
}

void UAudioComponent::SetLooping(const bool newLoop)
{
    settings.loop = newLoop;
    UpdateProxySettings();
}

void UAudioComponent::SetSpatialize(const bool newSpatialize)
{
    settings.spatialize = newSpatialize;
    UpdateProxySettings();
}

void UAudioComponent::SetMaxDistance(const float newMaxDistance)
{
    settings.maxDistance = newMaxDistance;
    UpdateProxySettings();
}

void UAudioComponent::SetAutoPlay(const bool newAutoPlay)
{
    autoPlay = newAutoPlay;
}

void UAudioComponent::UpdateProxySettings()
{
    if (IsRegistered())
        GetOwner()->GetWorld()->GetAudioScene().UpdateSourceSettings(proxyHandle, settings);
}

void UAudioComponent::HandleSourceFinished(FAudioSourceProxyHandle handle)
{
    if (handle == proxyHandle)
        OnAudioFinished.Broadcast(this);
}

void UAudioComponent::Play()
{
    if (IsRegistered())
        GetOwner()->GetWorld()->GetAudioScene().PlaySource(proxyHandle);
}

void UAudioComponent::Stop()
{
    if (IsRegistered())
        GetOwner()->GetWorld()->GetAudioScene().StopSource(proxyHandle);
}

bool UAudioComponent::IsPlaying() const
{
    if (!IsRegistered())
        return false;

    const FAudioSourceProxy* proxy = GetOwner()->GetWorld()->GetAudioScene().ResolveSource(proxyHandle);
    return proxy && proxy->playRequest != 0;
}

}