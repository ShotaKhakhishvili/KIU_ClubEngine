#include <Engine/Actors/AGameModeBase.h>

#include <Engine/Actors/APlayerStart.h>
#include <Engine/World/UWorld.h>

namespace CE
{
IMPLEMENT_CLASS(AGameModeBase)

APlayerController* AGameModeBase::Login() const
{
    return GetWorld()->SpawnActor(playerControllerClass ,{});
}

void AGameModeBase::RestartPlayer(APlayerController* playerController)
{
    if (!playerController || playerController->IsPendingDestroy())
        return;

    const FTransform start = FindPlayerStart();
    if (APawn* newPawn = SpawnDefaultPawnFor(playerController, start))
    {
        playerController->SetControlRotation(start.GetRotator());
        playerController->Possess(newPawn);
    }
}

void AGameModeBase::StartPlay()
{
    TArray<AActor*> actors;
    GetWorld()->GetAllActorsOfClass(actors);

    for (AActor* actor : actors)
    {
        if (!actor->IsPendingDestroy())
            actor->DispatchBeginPlay();
    }
}

APawn* AGameModeBase::SpawnDefaultPawnFor(AController* controller, const FTransform& transform)
{
    const TSubclassOf<APawn> pawnClass = GetDefaultPawnClassForController(controller);
    if (!pawnClass)
        return nullptr;

    return GetWorld()->SpawnActor(pawnClass, transform);
}

FTransform AGameModeBase::FindPlayerStart() const
{
    const APlayerStart* playerStart = GetWorld()->GetActorOfClass<APlayerStart>();
    return playerStart ? playerStart->GetActorTransform() : FTransform();
}

TSubclassOf<APawn> AGameModeBase::GetDefaultPawnClassForController(AController* controller) const
{
    if (controller && controller->GetDefaultPawnClass())
        return controller->GetDefaultPawnClass();
    return defaultPlayerPawn;
}

}