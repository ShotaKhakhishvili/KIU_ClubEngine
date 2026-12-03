#include <Engine/Camera/FPlayerCameraManager.h>

#include <Engine/Actors/APlayerController.h>
#include <Engine/World/UWorld.h>

namespace CE
{

const FMinimalViewInfo& FPlayerCameraManager::GetCameraView() const { return cachedView; }

FPlayerCameraManager::FPlayerCameraManager(APlayerController* inOwner)
    : owner(inOwner)
{
}

void FPlayerCameraManager::SetViewTarget(AActor* newViewTarget)
{
    viewTarget = newViewTarget ? TObjectHandle<AActor>(newViewTarget->GetHandle()) : TObjectHandle<AActor>{};
}

AActor* FPlayerCameraManager::GetViewTarget() const
{
    if (viewTarget.IsValid())
    {
        if (AActor* target = owner->GetWorld()->ResolveActor(viewTarget))
                return target;
    }

    if (APawn* pawn = owner->GetPawn())
        return pawn;

    return owner;
}

void FPlayerCameraManager::UpdateCamera()
{
    if (AActor* target = GetViewTarget())
        target->CalcCamera(cachedView);
}

}