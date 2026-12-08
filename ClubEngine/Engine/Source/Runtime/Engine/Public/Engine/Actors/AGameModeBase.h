#pragma once

#include <CoreUObject/TSubclassOf.h>

#include <Engine/Actors/AActor.h>
#include <Engine/Actors/APlayerController.h>

namespace CE
{

class AGameModeBase : public AActor
{
    GENERATED_BODY(AGameModeBase, AActor)

public:
    AGameModeBase() = default;

    virtual APlayerController* Login() const;
    virtual void RestartPlayer(APlayerController* playerController);

protected:
    friend class UWorld;

    virtual void StartPlay();

    virtual APawn* SpawnDefaultPawnFor(AController* controller, const FTransform& transform);
    virtual FTransform FindPlayerStart() const;

    virtual TSubclassOf<APawn> GetDefaultPawnClassForController(AController* controller) const;

    TSubclassOf<APlayerController>  playerControllerClass   = APlayerController::StaticClass();
    TSubclassOf<APawn>              defaultPlayerPawn       = ADefaultPawn::StaticClass();
};

}
