#pragma once

#include <CoreUObject/TObjectHandle.h>

#include <Engine/EngineTypes.h>

namespace CE
{

class AActor;
class APlayerController;

class FPlayerCameraManager
{
public:
    FPlayerCameraManager(APlayerController* ownerController);

    void UpdateCamera();

    void SetViewTarget(AActor* newViewTarget);
    AActor* GetViewTarget() const;

    const FMinimalViewInfo& GetCameraView() const;

private:
    APlayerController* owner;
    TObjectHandle<AActor> viewTarget;
    FMinimalViewInfo cachedView;
};

}
