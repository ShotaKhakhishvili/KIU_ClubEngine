#pragma once

#include <Core/ClubCore.h>

#include <CoreUObject/TObjectHandle.h>

#include <Asset/USound.h>

#include <Audio/FSoundSettings.h>
#include <Audio/Scene/FAudioSourceProxy.h>

namespace CE
{

class UWorld;

FAudioSourceProxyHandle         PlaySound2D             (UWorld& world, TObjectHandle<USound> sound, const FSoundSettings& settings = {});
FAudioSourceProxyHandle         PlaySoundAtLocation     (UWorld& world, TObjectHandle<USound> sound, const FVector& location, const FSoundSettings& settings = {});

}