#pragma once

#include <Engine/Actors/AActor.h>
#include <Engine/Components/UCameraComponent.h>

namespace CE
{

class ACameraActor : public AActor
{
    GENERATED_BODY(ACameraActor, AActor)

public:
    ACameraActor();

    UCameraComponent* GetCameraComponent() const;

    int32 autoActivateForPlayer = -1;

protected:
    void BeginPlay() override;

private:
    UCameraComponent* cameraComponent;
};
}
