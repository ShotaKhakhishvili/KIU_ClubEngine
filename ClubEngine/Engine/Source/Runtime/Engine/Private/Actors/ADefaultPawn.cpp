#include <Engine/Actors/ADefaultPawn.h>

#include <Core/Math/MathFunctions.h>

#include <Engine/Actors/APlayerController.h>
#include <Engine/Components/UCameraComponent.h>
#include <Engine/Input/UInputComponent.h>
#include <Engine/Input/InputModifiers/UInputModifierNegate.h>
#include <Engine/Input/InputModifiers/UInputModifierSwizzle.h>
#include <Engine/World/UWorld.h>

namespace CE
{

IMPLEMENT_CLASS(ADefaultPawn)

ADefaultPawn::ADefaultPawn()
{
    cameraComponent = CreateDefaultSubobject<UCameraComponent>("CameraComponent");
    cameraComponent->SetUsePawnControlRotation(true);
    rootComponent = cameraComponent;

    moveAction   = std::make_unique<UInputAction>(EInputActionValueType::Axis2D);
    moveUpAction = std::make_unique<UInputAction>(EInputActionValueType::Axis1D);
    lookAction   = std::make_unique<UInputAction>(EInputActionValueType::Axis2D);

    mappingContext = std::make_unique<UInputMapContext>();

    mappingContext->AddMapping(moveAction.get(), EKey::W);
    mappingContext->AddMapping(moveAction.get(), EKey::S)->AddModifier<UInputModifierNegate>();
    mappingContext->AddMapping(moveAction.get(), EKey::D)->AddModifier<UInputModifierSwizzle>();

    FActionKeyMapping* left = mappingContext->AddMapping(moveAction.get(), EKey::A);
    left->AddModifier<UInputModifierSwizzle>();
    left->AddModifier<UInputModifierNegate>();

    mappingContext->AddMapping(moveUpAction.get(), EKey::E);
    mappingContext->AddMapping(moveUpAction.get(), EKey::Q)->AddModifier<UInputModifierNegate>();

    mappingContext->AddMapping(lookAction.get(), EKey::MouseX);
    mappingContext->AddMapping(lookAction.get(), EKey::MouseY)->AddModifier<UInputModifierSwizzle>();
}

void ADefaultPawn::SetupPlayerInputComponent(UInputComponent* input)
{
    input->BindAction(moveAction.get(),   ETriggerEvent::Triggered, this, &ADefaultPawn::Move);
    input->BindAction(moveUpAction.get(), ETriggerEvent::Triggered, this, &ADefaultPawn::MoveUp);
    input->BindAction(lookAction.get(),   ETriggerEvent::Triggered, this, &ADefaultPawn::Look);
}

void ADefaultPawn::OnPossessedBy(AController* newController)
{
    Super::OnPossessedBy(newController);

    if (APlayerController* playerController = dynamic_cast<APlayerController*>(newController))
        playerController->GetPlayerInput().AddMappingContext(mappingContext.get());
}

void ADefaultPawn::OnUnpossessed()
{
    if (APlayerController* playerController = dynamic_cast<APlayerController*>(GetController()))
        playerController->GetPlayerInput().RemoveMappingContext(mappingContext.get());

    Super::OnUnpossessed();
}

void ADefaultPawn::Move(const FInputActionValue& value)
{
    const FQuat rotation = GetControlRotation().ToQuat();

    AddMovementInput(rotation.GetForward(), value.value.x);
    AddMovementInput(rotation.GetRight(),   value.value.y);
}

void ADefaultPawn::MoveUp(const FInputActionValue& value)
{
    AddMovementInput(FVector(0.0, 0.0, 1.0), value.value.x);
}

void ADefaultPawn::Look(const FInputActionValue& value)
{
    AddControllerYawInput(value.value.x * lookRate);
    AddControllerPitchInput(-value.value.y * lookRate);
}

void ADefaultPawn::Tick(const float dt)
{
    Super::Tick(dt);

    FVector input = ConsumeMovementInputVector();
    if (LengthSq(input) <= 0.0)
        return;

    if (LengthSq(input) > 1.0)
        input = Normalize(input);

    rootComponent->SetWorldLocation(GetActorLocation() + input * static_cast<double>(moveSpeed * dt));
}

}