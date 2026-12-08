#include <Engine/GameplayStatics.h>
#include <Engine/World/UWorld.h>

#include <Audio/Scene/FAudioScene.h>

namespace CE
{

namespace
{

FAudioSourceProxyHandle PlayOneShot(UWorld& world, const TObjectHandle<USound> sound, const FTransform& transform, const FSoundSettings& settings)
{
    if (!sound.IsValid())
        return {};

    FAudioSourceProxy proxy;
    proxy.sound = sound;
    proxy.settings = settings;
    proxy.localToWorld = transform;
    proxy.autoDestroy = true;

    FAudioScene& scene = world.GetAudioScene();

    const FAudioSourceProxyHandle handle = scene.AddSource(proxy);
    scene.PlaySource(handle);

    return handle;
}

}

FAudioSourceProxyHandle PlaySound2D(UWorld& world, const TObjectHandle<USound> sound, const FSoundSettings& settings)
{
    FSoundSettings settings2D = settings;
    settings2D.spatialize = false;

    return PlayOneShot(world, sound, FTransform{}, settings2D);
}

FAudioSourceProxyHandle PlaySoundAtLocation(UWorld& world, const TObjectHandle<USound> sound, const FVector& location, const FSoundSettings& settings)
{
    FSoundSettings settingsAtLocation = settings;
    settingsAtLocation.spatialize = true;

    return PlayOneShot(world, sound, FTransform(location), settingsAtLocation);
}

}