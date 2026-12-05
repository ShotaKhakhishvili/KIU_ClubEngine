#include <Engine/Actors/APawn.h>
#include <Engine/World/UWorld.h>
#include <Engine/Actors/APlayerController.h>

namespace CE
{

IMPLEMENT_CLASS(APawn)

AController* APawn::GetController()         const { return controller.IsValid() ? GetWorld()->ResolveActor(controller) : nullptr; }
FVector APawn::GetPendingMovementInput()    const  { return pendingMovementInput; }

void APawn::OnPossessedBy(AController* newController)
{
}

void APawn::OnUnpossessed()
{
}

void APawn::OnDestroyed()
{
    Super::OnDestroyed();

    if (AController* c = GetController())
        c->UnpossessInternal(this);
}

FRotator APawn::GetControlRotation() const
{
    if (const AController* c = GetController())
        return c->GetControlRotation();

    return rootComponent ? rootComponent->GetWorldRotation() : FRotator{};
}

void APawn::AddMovementInput(const FVector& worldDirection, const float scale)
{
    pendingMovementInput += worldDirection * static_cast<double>(scale);
}

void APawn::AddControllerYawInput(const float value)
{
    if (APlayerController* playerController = dynamic_cast<APlayerController*>(GetController()))
        playerController->AddYawInput(value);
}

void APawn::AddControllerPitchInput(const float value)
{
    if (APlayerController* playerController = dynamic_cast<APlayerController*>(GetController()))
        playerController->AddPitchInput(value);
}

FVector APawn::ConsumeMovementInputVector()
{
    const FVector result = pendingMovementInput;
    pendingMovementInput = {};
    return result;
}

UInputComponent* APawn::GetInputComponent() const
{
    return inputComponent;
}

void APawn::SetupPlayerInputComponent(UInputComponent* input)
{
    (void)input;
}

void APawn::CreatePlayerInputComponent()
{
    if (inputComponent)
        return;

    inputComponent = AddComponent<UInputComponent>("PawnInputComponent");

    if (inputComponent)
        SetupPlayerInputComponent(inputComponent);
}

void APawn::DestroyPlayerInputComponent()
{
    if (!inputComponent)
        return;

    GetWorld()->DestroyComponent(inputComponent);
    inputComponent = nullptr;
}
}