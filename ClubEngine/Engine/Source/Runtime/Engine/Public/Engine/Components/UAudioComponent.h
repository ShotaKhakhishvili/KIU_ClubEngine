#pragma once

#include <Core/Delegate/TMulticastDelegate.h>
#include <Core/Delegate/FDelegateHandle.h>

#include <CoreUObject/TObjectHandle.h>

#include <Asset/USound.h>

#include <Audio/FSoundSettings.h>
#include <Audio/Scene/FAudioScene.h>

#include <Engine/Components/USceneComponent.h>

namespace CE
{

class UAudioComponent : public USceneComponent
{
    GENERATED_BODY(UAudioComponent, USceneComponent)

public:
    UAudioComponent() = default;

    void                    Play                    ();
    void                    Stop                    ();
    bool                    IsPlaying               () const;

    void                    SetSound                (TObjectHandle<USound> newSound);
    TObjectHandle<USound>   GetSound                () const;

    void                    SetSettings             (const FSoundSettings& newSettings);
    const FSoundSettings&   GetSettings             () const;

    void                    SetVolume               (float newVolume);
    float                   GetVolume               () const;

    void                    SetPitch                (float newPitch);
    float                   GetPitch                () const;

    void                    SetPan                  (float newPan);
    float                   GetPan                  () const;

    void                    SetLooping              (bool newLoop);
    bool                    IsLooping               () const;

    void                    SetSpatialize           (bool newSpatialize);
    bool                    IsSpatialized           () const;

    void                    SetMaxDistance          (float newMaxDistance);
    float                   GetMaxDistance          () const;

    void                    SetAutoPlay             (bool newAutoPlay);
    bool                    IsAutoPlay              () const;

    TMulticastDelegate<UAudioComponent*>            OnAudioFinished;

protected:
    void                    OnTransformUpdated      () override;

    void                    OnRegister              () override;
    void                    OnUnregister            () override;

    void                    BeginPlay               () override;

private:
    void                    UpdateProxySettings     ();
    void                    HandleSourceFinished    (FAudioSourceProxyHandle handle);

    TObjectHandle<USound>                   sound;
    FSoundSettings                          settings;
    bool                                    autoPlay = false;

    FAudioSourceProxyHandle                 proxyHandle;
    FDelegateHandle                         finishedBinding;
};

}