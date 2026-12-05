#include <Engine/Components/UCameraComponent.h>

#include <Engine/Actors/AActor.h>
#include <Engine/World/UWorld.h>

namespace CE
{

IMPLEMENT_CLASS(UCameraComponent)

bool UCameraComponent::GetUsePawnControlRotation()          const { return usePawnControlRotation;  }
void UCameraComponent::SetUsePawnControlRotation(bool value)      { usePawnControlRotation = value; }

FMinimalViewInfo UCameraComponent::GetCameraView() const
{
    FMinimalViewInfo view{
        .pos = GetWorldLocation(),
        .rot = GetWorldRotationInQuat(),
        .fov = fov,
        .zNear = zNear,
        .zFar = zFar
    };

    if (usePawnControlRotation)
    {
        if (const APawn* pawn = dynamic_cast<APawn*>(GetOwner()))
        {
            FTransform controlTransform;
            controlTransform.SetRotation(pawn->GetControlRotation());
            view.rot = controlTransform.Rotation;
        }
    }

    return view;
}

}