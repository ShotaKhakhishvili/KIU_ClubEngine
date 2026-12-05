#include <Engine/Actors/ACameraActor.h>
#include <Engine/Actors/APlayerController.h>
#include <Engine/World/UWorld.h>

namespace CE
{

IMPLEMENT_CLASS(ACameraActor)

ACameraActor::ACameraActor()
{
    cameraComponent = CreateDefaultSubobject<UCameraComponent>("CameraComponent");
    rootComponent = cameraComponent;
}

UCameraComponent* ACameraActor::GetCameraComponent() const
{
    return cameraComponent;
}

void ACameraActor::BeginPlay()
{
    Super::BeginPlay();

    if (autoActivateForPlayer < 0)
        return;

    const auto& playerControllers = GetWorld()->GetPlayerControllers();
    if (autoActivateForPlayer >= static_cast<int32>(playerControllers.size()))
        return;

    if (APlayerController* playerController = GetWorld()->ResolveActor(playerControllers[autoActivateForPlayer]))
        playerController->SetViewTarget(this);
}

}

