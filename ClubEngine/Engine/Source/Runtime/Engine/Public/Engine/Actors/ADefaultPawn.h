#pragma once

#include <Engine/Actors/APawn.h>
#include <Engine/Input/UInputAction.h>
#include <Engine/Input/UInputMapContext.h>

#include <memory>

namespace CE
{

class UCameraComponent;

class ADefaultPawn : public APawn
{
    GENERATED_BODY(ADefaultPawn, APawn)

public:
    ADefaultPawn();

    void Tick(float dt) override;

    float moveSpeed = 10.0f;
    float lookRate  = 0.1f;

protected:
    void SetupPlayerInputComponent(UInputComponent* input) override;

    void OnPossessedBy(AController* newController) override;
    void OnUnpossessed() override;

private:
    void Move(const FInputActionValue& value);
    void MoveUp(const FInputActionValue& value);
    void Look(const FInputActionValue& value);

    UCameraComponent*                   cameraComponent = nullptr;

    std::unique_ptr<UInputAction>       moveAction;
    std::unique_ptr<UInputAction>       moveUpAction;
    std::unique_ptr<UInputAction>       lookAction;
    std::unique_ptr<UInputMapContext>   mappingContext;
};

}