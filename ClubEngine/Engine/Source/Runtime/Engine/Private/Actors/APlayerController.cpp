#include <Engine/Actors/APlayerController.h>
#include <Engine/World/UWorld.h>

#include <cmath>
#include <algorithm>

namespace CE
{

IMPLEMENT_CLASS(APlayerController)

FPlayerInput& APlayerController::GetPlayerInput()                           { return playerInput;                           }
const FPlayerInput& APlayerController::GetPlayerInput()             const   { return playerInput;                           }

FPlayerCameraManager& APlayerController::GetCameraManager()                 { return cameraManager;                         }
const FPlayerCameraManager& APlayerController::GetCameraManager()   const   { return cameraManager;                         }

void APlayerController::SetViewTarget(AActor* newViewTarget)                { cameraManager.SetViewTarget(newViewTarget);   }
AActor* APlayerController::GetViewTarget()                          const   { return cameraManager.GetViewTarget();         }

const FViewportRect& APlayerController::GetViewportRect()           const   { return viewportRect;                          }
void APlayerController::SetViewportRect(const FViewportRect& rect)          { viewportRect = rect;                          }

void APlayerController::AddYawInput(const float value)                      { rotationInput.yaw   += value;                 }
void APlayerController::AddPitchInput(const float value)                    { rotationInput.pitch += value;                 }

void APlayerController::PushInputComponent(TObjectHandle<UInputComponent> component)
{
    if (!component.IsValid())
        return;

    std::erase(pushedComponents, component);
    pushedComponents.push_back(component);
}

void APlayerController::PopInputComponent(TObjectHandle<UInputComponent> component)
{
    std::erase(pushedComponents, component);
}

void APlayerController::ProcessPlayerInput(float dt, const FInputState& inputState)
{
    std::erase_if(pushedComponents, [this](const TObjectHandle<UInputComponent>& h)
    {
        return GetWorld()->ResolveComponent(h) == nullptr;
    });

    TArray<UInputComponent*> inputStack;

    for (auto it = pushedComponents.rbegin(); it != pushedComponents.rend(); ++it)
        inputStack.push_back(GetWorld()->ResolveComponent(*it));

    if (const APawn* p = GetPawn(); p && p->GetInputComponent())
        inputStack.push_back(p->GetInputComponent());

    playerInput.Process(inputState, dt, inputStack);
    UpdateRotation();
}

void APlayerController::UpdateCamera()
{
    cameraManager.UpdateCamera();
}

void APlayerController::SetupInputComponent()
{
}

void APlayerController::OnPossess(APawn* newPawn)
{
    Super::OnPossess(newPawn);

    newPawn->CreatePlayerInputComponent();
    SetViewTarget(newPawn);
}

void APlayerController::OnUnpossess(APawn* oldPawn)
{
    Super::OnUnpossess(oldPawn);

    oldPawn->DestroyPlayerInputComponent();
    SetViewTarget(this);
}

void APlayerController::BeginPlay()
{
    Super::BeginPlay();

    inputComponent = AddComponent<UInputComponent>("PlayerInputComponent");

    if (inputComponent)
    {
        SetupInputComponent();
        PushInputComponent(TObjectHandle<UInputComponent>(inputComponent->GetHandle()));
    }
}

void APlayerController::UpdateRotation()
{
    if (rotationInput.yaw == 0 && rotationInput.pitch == 0)
        return;

    FRotator rotation = GetControlRotation();

    rotation.yaw = std::remainder(rotation.yaw + rotationInput.yaw, 360);
    rotation.pitch = std::clamp(rotation.pitch + rotationInput.pitch, -89.0, 89.0);

    SetControlRotation(rotation);

    rotationInput = {};
}

}