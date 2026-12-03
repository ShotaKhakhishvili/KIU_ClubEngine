#pragma once

#include <Engine/Input/FPlayerInput.h>
#include <Engine/Actors/AController.h>
#include <Engine/Camera/FPlayerCameraManager.h>

namespace CE
{

class APlayerController : public AController
{
    GENERATED_BODY(APlayerController, AController)
public:
    APlayerController() = default;

    FPlayerInput& GetPlayerInput();
    const FPlayerInput& GetPlayerInput() const;

    FPlayerCameraManager& GetCameraManager();
    const FPlayerCameraManager& GetCameraManager() const;

    void PushInputComponent(TObjectHandle<UInputComponent> component);
    void PopInputComponent(TObjectHandle<UInputComponent> component);

    void SetViewTarget(AActor* actor);
    AActor* GetViewTarget() const;

    const FViewportRect& GetViewportRect() const;
    void SetViewportRect(const FViewportRect& rect);

    void AddYawInput(float dYaw);
    void AddPitchInput(float dPitch);

protected:
    friend class UWorld;

    void ProcessPlayerInput(float dt, const FInputState& inputState);
    void UpdateCamera();

    virtual void SetupInputComponent();

    void OnPossess(APawn* newPawn) override;
    void OnUnpossess(APawn* oldPawn) override;

    void BeginPlay() override;

private:
    void UpdateRotation();

    FViewportRect                               viewportRect;
    FPlayerInput                                playerInput;
    FPlayerCameraManager                        cameraManager{this};
    UInputComponent*                            inputComponent = nullptr;
    TArray<TObjectHandle<UInputComponent>>      pushedComponents;
    FRotator                                    rotationInput;
};

}
