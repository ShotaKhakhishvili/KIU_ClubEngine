#pragma once

#include <CoreUObject/TSubclassOf.h>
#include <Engine/Actors/AActor.h>
#include <Engine/Actors/ADefaultPawn.h>
#include <Engine/Actors/APawn.h>

namespace CE
{

class AController : public AActor
{
    GENERATED_BODY(AController, AActor)

public:
    AController() = default;

    void Possess(APawn* newPawn);
    void Unpossess();
    APawn* GetPawn() const;

    void SetControlRotation(const FRotator& rotation);
    FRotator GetControlRotation() const;

    TSubclassOf<APawn> GetDefaultPawnClass() const;

protected:
    virtual void OnPossess(APawn* newPawn);
    virtual void OnUnpossess(APawn* oldPawn);

    void OnDestroyed() override;

    TSubclassOf<APawn>      defaultPawnClass = ADefaultPawn::StaticClass();
private:
    friend class APawn;

    void UnpossessInternal(APawn* p);

    TObjectHandle<APawn>    pawn;
    FRotator                controlRotation;
};

}
