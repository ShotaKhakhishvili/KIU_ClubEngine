#pragma once

#include <Engine/Input/UInputComponent.h>
#include <Engine/Actors/AActor.h>

namespace CE
{

class AController;

class APawn : public AActor
{
    GENERATED_BODY(APawn, AActor)
public:
    APawn() = default;

    AController* GetController() const;
    FRotator GetControlRotation() const;
    UInputComponent* GetInputComponent() const;

    void AddMovementInput(const FVector& worldDirection, float scale = 1.0f);
    void AddControllerYawInput(float value);
    void AddControllerPitchInput(float value);

    FVector GetPendingMovementInput() const;
    FVector ConsumeMovementInputVector();

protected:
    virtual void SetupPlayerInputComponent(UInputComponent* input);

    virtual void OnPossessedBy(AController* newController);
    virtual void OnUnpossessed();

    void OnDestroyed() override;

private:
    friend class AController;
    friend class APlayerController;

    void CreatePlayerInputComponent();
    void DestroyPlayerInputComponent();

    TObjectHandle<AController>  controller;
    UInputComponent*            inputComponent = nullptr;
    FVector                     pendingMovementInput{};
};

}
